# Low-latency C++ trading system

This project is a client-side trading system built in C++. It receives market data, builds a view of the market, runs trading strategies, and sends and manages orders through brokers or exchanges. The goal is to use the same trading engine with different market data providers, order gateway clients, and trading strategies, without having to rewrite the engine. Interactive Brokers and Alpaca are possible integrations; the system will also support adding a more advanced risk management engine later.

The book guides the design, but its simplified implementations are not necessarily the production approach. We are not building an exchange: the matching engine, market data publisher, and order gateway server are external components described here to explain what our side connects to.

**How to read this README:**

- **Production approach** describes the proposed direction for this project, not features already implemented.
- **Book — assumptions and methodology** separates the book's implementation choices from the project's design. The original notes and quotations are retained, including their terminology and wording.
- **Exchange reference** explains how the other side of the trading system works; it is not part of the project scope.

## Table of contents

- [Client Side](#client-side)
  - [Market Data Consumer](#market-data-consumer)
    - [Snapshot and incremental stream synchronizer](#snapshot-and-incremental-stream-synchronizer)
    - [Market data protocol decoder](#market-data-protocol-decoder)
  - [Trading Engine](#trading-engine)
    - [Limit Order Book](#client-limit-order-book)
    - [Trading Engine Features](#trading-engine-features)
    - [Feature Engine](#feature-engine)
    - [Trading Strategy](#trading-strategy)
    - [Execution System](#execution-system)
    - [Order Manager](#order-manager)
    - [Risk Manager](#risk-manager)
  - [Order Gateway Client](#order-gateway-client)
    - [TCP connection manager](#tcp-connection-manager)
    - [Order gateway protocol encoder and decoder](#order-gateway-protocol-encoder-and-decoder)
  - [Client-side architecture and production requirements](#client-side-architecture)
  - [Future Features](#future-features)
- [Exchange reference](#exchange-reference)
  - [Order Book](#exchange-order-book)
  - [Components](#exchange-components)
    - [Matching Engine](#matching-engine)
    - [Order Gateway Server](#order-gateway-server)
    - [Market Data Publisher](#market-data-publisher)
    - [Snapshot Synthesizer](#snapshot-synthesizer)
  - [Architecture (book's exchange design)](#exchange-architecture)

---

<a id="client-side"></a>

## Client Side

This is our side!

<img width="1256" height="452" alt="TRADING CLIENT" src="https://github.com/user-attachments/assets/ca3b82dd-29c1-43e4-a031-8d1a694422e3" />

The rest of the document goes into each one of these. Each section contains not only how the book will do it - which is instructive, but also how the industry does it.

### Project architecture at a glance

The market data and order gateway clients are independent of the trading engine. Both translate provider-specific messages into or out of a normalized internal format. A market data provider does not have to be the same as the execution provider.

```mermaid
flowchart TB

    subgraph EXCHANGE["TRADING EXCHANGE — External Infrastructure"]
        direction LR

        subgraph MDP["Market Data Publisher Thread"]
            direction TB
            ENCODER["Market Data Protocol Encoder"]
            SNAPSHOT["Snapshot Synthesizer"]
            ENCODER --> SNAPSHOT
        end

        subgraph ME["Matching Engine Thread"]
            direction TB
            MATCH["Matching Algorithm"]
            EBOOK["Exchange Limit Order Book<br/>Bids and Asks"]
            MATCH <--> EBOOK
        end

        subgraph OGS["Order Gateway Server Thread"]
            direction TB
            SCODEC["Order Protocol<br/>Decoder & Encoder"]
            FIFO["FIFO Sequencer"]
            TCP_SERVER["TCP Connection Manager"]
            SCODEC <--> FIFO
            FIFO <--> TCP_SERVER
        end

        ME -->|Lock-free queue: Market updates| ENCODER
        SCODEC -->|Lock-free queue: Order requests| ME
        ME -->|Lock-free queue: Order responses| SCODEC
    end

    ENCODER --> INC["Incremental Stream"]
    SNAPSHOT --> SNAP["Snapshot Stream"]

    subgraph CLIENT["MARKET PARTICIPANT — Our Trading System"]
        direction LR

        subgraph MDC["Market Data Consumer Thread"]
            direction TB
            SYNC["Snapshot & Incremental<br/>Stream Synchronizer"]
            DECODER["Market Data Protocol Decoder"]
            NORMALIZER["Market Data Normalizer"]
            SYNC --> DECODER
            DECODER --> NORMALIZER
        end

        subgraph TE["Trading Engine Thread"]
            direction TB

            BOOK["Local Limit Order Book<br/>Bids and Asks"]
            FEATURE["Feature Engine"]
            STRATEGY["Trading Strategy"]
            OMS["Order Manager"]
            RISK["Risk Manager"]

            BOOK --> FEATURE
            BOOK --> STRATEGY
            BOOK --> RISK
            FEATURE --> STRATEGY
            STRATEGY <-->|Orders and state| OMS
            OMS <-->|Risk evaluation| RISK
        end

        subgraph OGC["Order Gateway Client Thread"]
            direction TB
            CCODEC["Order Gateway Protocol<br/>Encoder & Decoder"]
            TCP_CLIENT["TCP Connection Manager"]
            CCODEC <--> TCP_CLIENT
        end

        NORMALIZER -->|Lock-free queue: Market updates| BOOK
        OMS -->|Lock-free queue: Approved orders| CCODEC
        CCODEC -->|Lock-free queue: Execution reports| OMS
    end

    INC -->|UDP Multicast| SYNC
    SNAP -->|UDP Multicast| SYNC

    TCP_CLIENT -->|TCP: Order requests| TCP_SERVER
    TCP_SERVER -->|TCP: Private responses| TCP_CLIENT

    classDef publisher fill:#b97b9f,stroke:#784563,color:#000
    classDef matching fill:#e99b9b,stroke:#a45c5c,color:#000
    classDef gateway fill:#f1c644,stroke:#a88a24,color:#000
    classDef consumer fill:#b97b9f,stroke:#784563,color:#000
    classDef trading fill:#97ca80,stroke:#608b4c,color:#000
    classDef network fill:#e5e7eb,stroke:#64748b,color:#000

    class ENCODER,SNAPSHOT publisher
    class MATCH,EBOOK matching
    class SCODEC,FIFO,TCP_SERVER,CCODEC,TCP_CLIENT gateway
    class SYNC,DECODER,NORMALIZER consumer
    class BOOK,FEATURE,STRATEGY,OMS,RISK trading
    class INC,SNAP network

    style EXCHANGE fill:#729dcc22,stroke:#729dcc
    style CLIENT fill:#729dcc22,stroke:#729dcc
    style MDP fill:#b97b9f22,stroke:#b97b9f
    style ME fill:#e99b9b22,stroke:#e99b9b
    style OGS fill:#f1c64422,stroke:#f1c644
    style MDC fill:#b97b9f22,stroke:#b97b9f
    style TE fill:#97ca8022,stroke:#97ca80
    style OGC fill:#f1c64422,stroke:#f1c644
```

This diagram describes the proposed logical components, not a fixed thread layout. Logging, persistence, and monitoring support the entire system.

<a id="market-data-consumer"></a>

### Market Data Consumer

**Production approach:** Use provider-specific adapters for live and historical market data. Normalize market state changes, instrument updates, trades, quotes, order updates, and market statistics into internal events. Use the provider’s documented transport and message format; UDP multicast, TCP, and WebSocket feeds do not all provide the same data or recovery mechanisms. A full order book is only possible when the feed provides the required depth and updates.

Subscribes to, consumes, and decodes the public market data published by the exchange.
It is responsible for subscribing to and consuming the multicast network traffic that the exchange publishes, decoding and normalizing the market data it reads from the exchange protocol to an internal format, and implementing packet drop-related synchronization mechanisms.

#### Subscribing to market data

Typically, in the interest of load balancing, the exchange groups different trading instruments on different multicast stream addresses. This lets clients choose a subset of all the data that the exchange is publishing, depending on the trading instrument and products that the client is interested in. 
Typically, this involves the clients joining the correct multicast streams, the addresses of which are public information available from the exchange.

#### Message decoding

The next thing the market data consumer needs to do is convert from the exchange market data protocol into an internal format that the rest of the components in the participant’s system use.
Depending on the exchange market data protocol, this part of the component can vary in complexity and performance latencies. The fastest protocols are the ones where minimal decoding is required, such as EOBI and SBE, which are just binary-packed structures.
What this means is that the market data format is such that decoding the stream just involves reinterpreting the byte stream as the binary-packed structure we expect to find in the stream and is as fast as it gets. More complicated protocols such as FAST generally take longer to decode and normalize.

> **Production note:** Binary decoding must account for message length, alignment, byte order and the provider’s schema; do not assume a raw cast is always safe. See also [Market Data Publisher](#market-data-publisher) for the message definitions.

#### Incremental and snapshot streams

To make sure that market participants see market data packets in the correct order, as well as detect packet drops when they occur, typically, there are packet-level and instrument-level sequence numbers that the participants should check.
Another thing that needs to be designed, both on the exchange market data publisher and the participants’ market data consumers, is a mechanism to recover from such packet drops. Hence, the client’s trading system needs to perform some synchronization to get the current and complete state of the limit order book.
Usually, the exchange market data streams are broken down into two major groups – snapshot streams and incremental streams. 
The incremental market data stream assumes that the market participant already has the correct view of the limit order book maintained by the matching engine, and this stream only publishes incremental updates to the previous state of the order book. 
This means that this stream is much lower in bandwidth requirements since it publishes only incremental updates to the book. 
Typically, under normal operating conditions, it is expected that market participants only be subscribed to the incremental streams to maintain the correct state of the order book.
**Incremental Data Streams**: If the client drops a packet from this stream, then the state of the order book that they maintain might be inconsistent with what the matching engine has. The mechanism to handle this failure is to clear or reset the order book that the participant maintains. 
Then it needs to subscribe to the snapshot stream, which contains data for the full state of the entire order book (instead of only incremental updates) to synchronize to the correct state of the book once again. 
The protocol here is to clear the book, start queuing up incremental updates received from the incremental stream and wait to build the full state of the order book, and then apply the incremental updates to that full order book to finish the synchronization. 
**Snapshot Data Streams**: As we mentioned before, the snapshot market data stream contains data that can be used to build the full order book from a completely empty state. 
Usually, this stream just contains a thorough list of Order Add messages corresponding to every single passive order that exists in the order book. The exchange usually throttles how often this list is updated and published
This is because, since this stream contains information about all the orders in the order book for every single trading instrument, it can become quite bandwidth-heavy.
Additionally, since packet drops are an exceedingly rare occurrence and participants do not mind waiting a few seconds when they first start up to grab the correct state of the order book, the throttling does not usually have a large negative impact.

The Market Data Consumer is formed by two main components: 
1. Snapshot and incremental stream synchronizer
2. Market data protocol decoder

<a id="snapshot-and-incremental-stream-synchronizer"></a>

#### 1. Snapshot and incremental stream synchronizer

The market data consumer needs to have a subcomponent that can be used to subscribe to the snapshot stream in addition to being subscribed to the incremental stream.
When a client drops a market data packet from the incremental stream, it does not have the correct view of the limit order book.
In such a scenario, the correct recovery/synchronization procedure is to clear the limit order book, subscribe to the snapshot stream, and wait till a full snapshot of the order book is received. 
Additionally, the updates that continue to come in over the incremental market data stream need to be queued up. 
Once the full snapshot is received and all incremental updates starting from the sequence number of the last update in the snapshot are also queued up and available, we are done. 
At this point, the limit order book is reconstructed from the snapshot stream, and all queued-up incremental updates are applied to this book to synchronize/catch up with the exchange.
At this point, the consumer can stop consuming data from the snapshot stream and leave the snapshot stream, and only consume data from the incremental stream.

> **Production approach:** Detect gaps or stale data where the feed supports it. Mark the affected market state invalid, recover using the provider’s snapshot/replay procedure, and resume trading only when the required state is synchronized.

<a id="market-data-protocol-decoder"></a>

#### 2. Market data protocol decoder

This component translates the data from the exchange feed format to the internal format of the trading strategy framework.
This is usually a subset of the fields that the exchange provides and is often normalized across different trading exchanges to make the trading strategy framework independent of exchange-specific details. 

> **Production approach:** Implement only the decoders required by the selected feeds (for example, a provider API, ITCH, or SBE). Keep these decoders outside the trading strategy.

> **Book — assumptions and methodology**
>
> (Book) For our market data consumer infrastructure, we will keep this component quite simple since we will be using a packed binary structure, but as mentioned before, in practice, this can be a much more complicated format such as FAST.

<a id="trading-engine"></a>

### Trading Engine

Where intelligence lies.

<img width="1256" height="452" alt="TRADING CLIENT" src="https://github.com/user-attachments/assets/6a58f230-41ef-4281-84df-ceea4bd303e3" />

> **Production approach:** Keep the trading engine independent of brokers, data feeds and specific strategies. Use the market data needed by each strategy and support order types only when the selected venue supports them. The order manager and pre-trade risk checks will be part of the initial system; more advanced risk analytics can be added later.

In our trading infrastructure, we will implement a few basic risk metrics, such as position, total loss, and messaging rates for order requests.It is the system that:
1. Processes normalized market data updates
2. Builds a view into the market conditions
3. Computes trading analytics to find trading opportunities
4. Execute trades

> **Book context:** The introductory sentence above about a few basic risk metrics describes the book’s initial implementation; the four responsibilities also describe the role of our trading engine.

> **Book — assumptions and methodology**
>
> (Book) "We will assume the market participants only send limit orders and specify the side of the order, quantity, and price. Limit orders are orders that can only execute at a price that is at, or better than, the price specified by the market participant."

<a id="client-limit-order-book"></a>

#### Limit Order Book

The limit order book in the trading strategy framework is similar to the one that the exchange matching engine builds.
The requirement to support efficient insertion, modification, and deletion of orders into this book still applies here. 
The other goal here is to also make this order book accessible for use cases that the feature engine and trading strategy components require.

Note that it is not strictly necessary that the client must build the entire order book, especially if the trading strategies do not require information that is that granular.

Examples of when building the whole order book is not necessary:
- A simple example of such a case would be strategies that only care about knowing the prices and/or quantity of the most aggressively priced orders – that is, the highest bid price and lowest offer price (known as Top Of Book (TOB) or Best Bid and Offer (BBO))
- Another example would be strategies that only rely on trade prices to make decisions and do not require a view into the full order book.

**Hidden information:**

One thing to reiterate here is that the order book that the client builds is slightly different from the one that the exchange maintains because the client does not usually know which order belongs to which market participant.
Additionally, depending on the exchange, a few more pieces of information might be hidden from the market participants, such as which orders are icebergs, which new orders are stop orders, self-match-prevention considerations, and so on.

| Concept | Definition | Example |
|---|---|---|
| **Iceberg Order** | An order that displays only a portion of its total quantity to the market. | Sell 10,000 shares while displaying only 500. |
| **Stop Order** | An order that remains dormant until a specified trigger price is reached. | A sell order activates when the stock trades at $95. |
| **Self-Match Prevention (SMP)** | A mechanism that prevents a market participant's own buy and sell orders from matching against each other. | The matching engine prevents Client A's buy order from executing against Client A's sell order. |

**IMPORTANT**: Another thing to understand is that the book that the trading participants have is a slightly delayed version of the order book that the matching engine has.
This is because there is some latency between the matching engine updating its order book to the trading client getting the market updates corresponding to the changes and updating their book.

**In practice:**

There can be various use cases; 

- One example is being able to synthesize a BBO or TOB quickly and efficiently for components that only need the best prices and quantities. 
- Another example would be the ability to track the strategy’s own orders in the limit order book to find where they are in the FIFO queue at a price level. 
- Yet another example would be the ability to detect executions on a strategy’s orders from the public market data feed, which can be a big boost during times when the private order feed is lagging behind the public market data feed. 
- In practice, these details are extremely important since the advantage one gains from detecting executions from both the order responses and market data can be tens, hundreds, or even thousands of microseconds in latency. 

> **Production approach:** Maintain top-of-book, market-by-price or market-by-order state as needed and supported by the feed. Track our own orders through private execution reports and use public market data as a supplementary signal, not as the sole confirmation of fills. Handle special order types and self-match prevention according to venue capabilities.

> **Book — assumptions and methodology**
>
> (Book) we will build a full order book in our trading framework, but we just wanted to point out that it is not strictly necessary in all cases.

> **Book — assumptions and methodology**
>
> (Book) For the purposes of this book, we will ignore and not implement such special functionality. 

> **Book — assumptions and methodology**
>
> (Book) Implementing these details in the trading strategies we build in this book is out of the scope of what we can cover. Here, we will use the lock-free queue.

<a id="trading-engine-features"></a>

#### Trading Engine Features

Trading strategies need to implement various trading signals and intelligence on top of the prices, liquidity, trade transactions, and order book published by the exchange.
It can be a combination of technical analysis style indicators, statistical predictive signals and models, and market microstructure-related statistical edges.

The component inside the trading system that constructs and wires together a collection of such predictive signals is often referred to as a feature/signal/indicator engine.

> **Production approach:** Keep features separate from trading decisions so new indicators and models can be added without modifying the market data or order gateway clients.

> **Book — assumptions and methodology**
>
> (Book) Discussion of various kinds of trading signals and predictive analysis is outside the scope of this book
> (Book) We will build a minimal feature engine for our trading strategies, but we reiterate here that feature engines can get quite sophisticated and complicated depending on the strategy’s complexity.

<a id="feature-engine"></a>

#### Feature Engine

This feature will be updated when there are substantial changes to the order book in terms of price or liquidity and as trades occur in the market.
When the feature is updated, the trading strategy can use the new feature value to re-evaluate its position, live orders, and so on to make a trading decision.

> **Production approach:** Allow multiple features and define which market events update each one.

> **Book — assumptions and methodology**
>
> (Book) Our feature engine will only support a single feature computed from the data available from our order book, and this single feature will be used to drive our trading strategies.

<a id="trading-strategy"></a>

#### Trading Strategy

The trading decisions depend on the trading algorithm itself, the feature values from the feature engine, the state of the order book, the prices and FIFO position of the strategy’s orders in the order book, risk evaluations from the risk manager, the state of the live orders from the order manager, and so on.
This is where most of the complexity of the trading strategy framework resides because it needs to handle a lot of different conditions and execute the orders safely and profitably.

1. Market-making:
Market-making strategies have passive orders in the book and rely on other market participants crossing the spread to trade against us.
2. Market-taking:
Market-taking are the strategies that cross the spread and send aggressive orders to take out passive liquidity.

> **Production approach:** Make strategies interchangeable. Strategies generate order requests rather than calling a broker directly; the order manager and risk manager handle the order lifecycle and limits.

> **Book — assumptions and methodology**
>
> (Book) we will build two distinct kinds of basic trading algorithms – market-making and market-taking.

<a id="execution-system"></a>

#### Execution System

The subcomponent in the trading infrastructure responsible for sending, modifying, and canceling orders – basically, managing a strategy’s orders at the exchange – is called the execution system. 
The ability to react quickly to market data and order responses coming from the exchange and send out order requests as quickly as possible is extremely important. 
A large part of a high-frequency trading system’s profitability and sustainability depends on achieving the lowest possible latencies in the execution systems.

(Picture of the Trading System)

See the [Trading Engine diagram](#trading-engine) above and the [Order Gateway Client diagram](#order-gateway-client) below.

> **Production approach:** Measure internal processing and external execution latency separately. Preserve order integrity during disconnects, partial sends, rejects and retries.

<a id="order-manager"></a>

#### Order Manager

Laymen definition: In some sense, the order manager is like the limit order book, except it manages a tiny subset of the orders that belong to the strategy.
Formal definition: The order manager component is an abstraction that hides the lower-level details of sending order requests, managing the states of active orders, handling in-flight conditions for these orders, handling responses from the exchange, handling scenarios around partial and full executions of orders, and managing positions.
Implementation: The order manager also builds and maintains a couple of different data structures to track the state of the strategy’s orders. 
Order manages needs to handle scenarios like in-flight conditions, efficiently.

**In-flight condition example:**

Scenario where the client tries to cancel an active order and sends a cancel request to the exchange. But while this cancel request is in-flight to the exchange, the matching engine at the exchange executes the order because an aggressor that would match this order shows up. Then, by the time the cancel request finally reaches the matching engine, the order is already executed and removed from the limit order book at the exchange, resulting in a cancel reject for this request.

> **Production approach:** Track order IDs, order states, partial fills, cancel/replace requests and in-flight conditions. Reconcile outstanding orders and positions with the broker on reconnect or restart, and handle duplicate execution reports safely.

> **Book — assumptions and methodology**
>
> (Book) we will build an order manager that can be used to manage passive and aggressive orders and can handle all these different conditions.

<a id="risk-manager"></a>

#### Risk Manager

<img width="1004" height="600" alt="RISKS" src="https://github.com/user-attachments/assets/60349879-302b-48e7-8afa-d780995fece8" />

Technically speaking, in practice, there are multiple layers of risk management systems in a modern electronic trading ecosystem.

In practice, there are risk management systems in:
1. the client’s trading strategy framework, 
2. order gateway clients in the market participant’s system, 
3. and backend systems at the clearing broker’s end.

Roles:
1. It tracks the different risk metrics discussed in the section below.
2. It needs to notify the trading strategy about events where risk limits are breached so that the trading strategy can reduce risk and/or shut down safely. 

> **Production approach:** Start with mandatory pre-trade limits and a kill switch before enabling live orders. Track realized positions and outstanding orders, evaluate both worst-case long and short exposure, and monitor losses, volume and message rates. Keep an interface for the future risk management engine; see [Future Features](#future-features).

| Risk Type | Definition | Example |
|---|---|---|
| **Order Quantity Risk** | Limits the maximum quantity per order to prevent accidental oversized orders (fat-finger errors). | Reject an order for 100,000 shares when the maximum allowed is 1,000. |
| **Realized Position Risk** | Limits the actual position held in an instrument, excluding outstanding orders. | Prevent a strategy from holding more than 5,000 shares of AAPL. |
| **Worst-Case Position Risk** | Limits potential exposure by considering the current position and outstanding orders that could increase it. | Holding 1,000 shares with outstanding buy orders for 3,000 shares creates a potential position of 4,000 shares. |
| **Realized and Unrealized Loss Risk** | Limits losses from both completed trades and open positions marked to current market prices. | $2,000 in realized losses plus $3,000 in unrealized losses triggers a $5,000 loss limit. |
| **Traded Volume Risk** | Limits cumulative traded quantity to prevent runaway algorithms and excessive trading. | Stop trading after executing 50,000 shares in a single day. |
| **Order Rate Risk** | Limits the number of orders submitted within a specified time window. | Allow a maximum of 100 orders per second. |
| **Trade Rate Risk** | Limits the number or volume of executions within a specified time window. | Stop submitting new orders after 500 executions within one minute. |
| **Loss Rate Risk** | Limits how much money a strategy can lose within a specified time window. | Halt the strategy if it loses $1,000 within 30 seconds. |

**Risks Summary:**

- Based on order quantities (Fat Finger):  in practice are referred to as Fat Finger errors, to refer to what would happen if a user accidentally pressed more keys than intended.
- **IMPORTANT** Not only is it important to 1. track the realized losses for a strategy when the strategy opens and closes positions but it is also important to 2. track the open positions against the market prices.
- The risk management system needs to compute realized and UNREALIZED losses in near real time to get an accurate view of the actual risk.
- Trading volume risk management: the simplest implementation would be to have a cap on how much volume a strategy is allowed to trade for a trading instrument before it automatically stops sending any new orders or trading further. 
- Rate risk management (orders, trades and losses): These are implemented by either resetting the counters for the underlying metric (number of orders or number of trades or traded volume or loss) at the end of the time-period window or using a rolling counter of these metrics. These risk metrics also implicitly prevent the trading strategy from behaving unexpectedly during periods of super-heightened volatility or flash crash-style scenarios.

> **Book — assumptions and methodology**
>
> (Book) We will only implement a minimal risk management system in the trading strategy framework.
> (Book) In our trading infrastructure, we will implement a few basic risk metrics, such as position, total loss, and messaging rates for order requests.

<a id="order-gateway-client"></a>

### Order Gateway Client

<img width="804" height="456" alt="GATEWAY_CLIENT" src="https://github.com/user-attachments/assets/fea7e210-b3b7-4b5c-a45b-25dd4c53fb13" />

Connection: It is a TCP client that connects to the exchange’s order gateway server. 
Decoder of Exchange Client Orders Specific Messages: The other task that this component performs is receiving updates from the exchange on this TCP connection, decoding the messages received from the exchange order messaging protocol into a normalized internal format for use by the rest of the system. 
Encoder of Trading Engine Specific Orders: Finally, the order gateway client component is also responsible for taking the order actions requested by the trading framework and encoding them in the order messaging format that the exchange understands and sending it through to the exchange.

> **Production approach:** Use a common order gateway interface with provider-specific adapters for order submission, modification, cancellation and execution reports. IBKR can use its native C++ API, Alpaca can use its supported API, and a FIX-compatible venue can use a FIX session. Do not require every broker to use FIX or a direct exchange TCP connection. Start with paper trading and add live connectivity only after validation.

#### Connection reliability

Must always maintain a reliable TCP connection to the exchange (for both outgoing and incoming order messages).
In addition to the reliability mechanisms implemented by the TCP networking protocol itself, there usually exists an application-level reliability mechanism implemented by the exchange and the participants. 
This application-level reliability mechanism usually consists of strictly incrementing sequence numbers on the messages sent from exchange to client and from client to exchange.
Additionally, there can be heart-beating mechanisms in place, which are simply messages sent from exchange to client and client to exchange to check whether a connection is still active during periods of low activity.
Additionally, there are mechanisms to authenticate and identify clients when they first connect, and this is usually implemented as a handshake mechanism with user identification and password, and so on. 
There can be additional administrative messages, such as the logon authentication message, and it depends on the exchange and can have a wide range of purposes.

There are two simple components that make up the order gateway client inside the market participant’s trading system:
1. TCP connection manager
2. Order gateway protocol encoder and decoder

<a id="tcp-connection-manager"></a>

#### 1. TCP connection manager:

The order gateway client in a market participant’s trading system oversees connecting to the exchange order gateway server and managing that connection. 
**IN PRACTICE**, a single participant will have multiple connections to the exchange for load balancing, redundancy, and latency reasons. 

> **Production approach:** Handle authentication, connection status, timeouts, reconnects and reconciliation according to the provider’s API. Use heartbeat and sequence recovery mechanisms where supported.

<a id="order-gateway-protocol-encoder-and-decoder"></a>

#### 2. Order gateway protocol encoder and decoder:

The order messaging format encoder and decoder translate order requests from the internal format that the trading strategy uses to the exchange format and translate order responses and execution notifications from the exchange to an internal format for the strategy framework.

> **Production approach:** Translate between the internal order/event format and the provider’s protocol. Use an established FIX engine for FIX session handling, rather than inventing an order messaging protocol.

> **Book — assumptions and methodology**
>
> (Book) This component can vary in complexity depending on the exchange format, but for our trading system, we will keep the encoding and decoding complexity low by using a binary-packed structure.

<a id="client-side-architecture"></a>

### Client-side architecture and production requirements

The production approach applies the low-latency C++ features from the book to our side, rather than implementing the exchange itself.

| Component | Production approach |
|---|---|
| Threads and CPU affinity | Start with clear ownership of market data, trading state, execution and logging; choose thread placement based on benchmarks. |
| Lock-free queues | Use an SPSC queue only when there is one producer and one consumer. Define capacity and overflow handling; use separate logging queues when multiple threads produce logs. |
| Memory pools and buffers | Preallocate where useful, check bounds and avoid unnecessary copying on critical paths. |
| Networking | Handle partial sends, non-blocking connection completion, TCP message framing, read readiness, timeouts and reconnects. |
| Market data | Validate data, handle gaps and stale state, and use historical replay for testing. |
| Orders and risk | Track order states, enforce limits before sending orders, reconcile state after failures and provide an emergency stop. |
| Logging and persistence | Keep asynchronous diagnostic logs and recoverable order/execution records; protect credentials. |
| Testing and performance | Test disconnects, rejects, partial fills, queue overflow and recovery; measure throughput and latency distributions. |

The exact broker integrations, data subscriptions, thread layout and performance targets remain to be decided and validated. The book’s exchange-side threading and queue choices are retained under [Architecture (book’s exchange design)](#exchange-architecture).

<a id="future-features"></a>

### Future Features

#### Risk Management Engine

> **Production approach:** Extend the initial risk manager with portfolio exposure, market risk, stress testing and other risk analytics through a defined interface. Keep mandatory pre-trade checks in place from the first live-trading version.

---

<a id="exchange-reference"></a>

## Exchange reference

The following original exchange-side notes explain the services our trading system consumes. They are retained for reference only, including the book’s matching engine and publisher implementation choices.

### Exhange Side

This is the exchange's side architecture, not our side.

<img width="875" height="311" alt="TRADING EXCHANGE" src="https://github.com/user-attachments/assets/ceaa1f32-f559-4e64-b125-875392fd4a4a" />

<a id="exchange-order-book"></a>

#### Order Book

Two things to note here as far as order modification is concerned are as follows:

- When orders are modified to reduce the quantity, the priority or position of the order in the queue does not change
- When orders are modified to increase the quantity or the price of the order is modified, it has the equivalent effect of canceling the order and sending the order with the new price and quantity values (i.e., a new priority will be assigned to it)

<a id="exchange-components"></a>

#### Components

> **Book — assumptions and methodology**
>
> Each component on the exchange side will be a thread so that when the order book is pressured by high market volatility,
> each of the components will not slow the others down.

<a id="matching-engine"></a>

##### Matching Engine

It has a bidirectional (two lock-free queues) with the Gateway server because it needs to consume the incoming bids/asks
and it needs to tell the gateway server the orders that have been modified because of cancellation, repositioning in the order book
because of price or quantity changes - like those notifications I receive when I change orders - stop loss, for example.

It has a one-directional queue with the market data publisher because it sends it the data and it doesn't need to receive any data from the publisher.

> **Book — assumptions and methodology**
>
> Note that FIFO is just one ordering criterion; modern electronic trading markets have different types of matching algorithms, such as Pro Rata and some mix of FIFO and Pro Rata.
> Pro Rata is simply a matching algorithm where larger orders get larger fills from aggressive orders regardless of where they are in the FIFO queue. For our matching engine, we will only implement the FIFO matching algorithm.

The matching engine needs to generate a response for order requests and send them back to the order gateway server. Additionally, it also needs to inform the order gateway server about executions that happen on the participant’s orders so that they can be informed about the trades. So, it needs a bi-directional queue, or one queue from the order gateway server to the matching engine and another queue from the matching engine to the order gateway server.

We need to maintain the bids and asks in the correct sorted order on both sides to facilitate efficient matching when aggressive orders come in. We need to be able to efficiently insert and remove orders from the price levels to support operations such as adding, modifying, and deleting orders based on client requests.

<a id="order-gateway-server"></a>

##### Order Gateway Server

<img width="934" height="447" alt="ORDER_GATEWAY_sERVER" src="https://github.com/user-attachments/assets/5b85d728-b906-4faa-b882-8624c7f20a92" />

The matching engine needs to generate a response for order requests and send them back to the order gateway server. Additionally, it also needs to inform the order gateway server about executions that happen on the participant’s orders so that they can be informed about the trades. 
So, it needs a bi-directional queue, or one queue from the order gateway server to the matching engine and another queue from the matching engine to the order gateway server.

The order gateway infrastructure relies on TCP because it needs a reliable method of communicating with the clients, and packet drops here are difficult to handle gracefully without TCP.
Intuitively, it should be clear that it would be a major headache if clients were not sure that their orders reached the exchange or if clients weren’t sure they received immediate notifications when their orders are updated or matched.
To receive and process public market data, a participant does not need to have any orders in the order book. But to receive private order gateway notifications the participant must have orders in the book, otherwise, there is nothing for the exchange to notify the client privately about.
The order gateway component sending facilitates a bi-directional communication channel. What this means is that clients can send order requests to the exchange such as new orders, modify orders, cancel orders, and so on. On the other hand, as we discussed, the exchange uses the order gateway infrastructure to send private notifications for market participants’ orders. 
This component is responsible for setting up a TCP server that listens to and accepts incoming TCP connections from market participants’ order gateway clients.
It is also responsible for detecting clients who disconnect and removing them from the list of active connections.
Finally, this component needs to forward order responses from the matching engine to the correct client for which the response is meant (sockets come handy here).
To maintain fairness, client responses must be processed in the exact order they were received at the exchange infrastructure. So, the FIFO sequencer must ensure that it forwards client requests to the matching engine across the different client connections that the TCP connection manager maintains in the order in which they are received.

**Attack Scenario**

Quote stuffing: flooding the matching engine's inbound network ports with millions of order-entry, modification, or cancellation messages right before the Market-on-Close (MOC) cutoff to physically congest the network gateway and starve competing participants from getting their orders sequenced before the bell.
This is mitigated (on the exchange side) through: Order-to-Trade Ratio (OTR) fees, Per-Port Message Caps (Throttling), Strict Ingress Timestamping, real-time anomaly detection, etc.

It also has an encoder-decoder compoenent reponsible for translating between the exchange messaging protocol and what the exchange internally uses for its matching engine.

> **Book — assumptions and methodology**
>
> For this book’s purposes, we will have a simple exchange order messaging protocol that uses packed binary structures and has additional information on top of the format the exchange matching engine uses.

<a id="market-data-publisher"></a>

##### Market Data Publisher

<img width="816" height="413" alt="MARKET_DATA_PUBLISHER" src="https://github.com/user-attachments/assets/686f953f-4790-4afe-a4b2-b28e1f16c437" />

Another communication channel is when the matching engine generates and sends market data updates to reflect the updated state of the limit order book for the public market data publisher component.
The market data network level protocol can be TCP or UDP but generally, the preferred protocol in practice is UDP. 
This design is not without some drawbacks, namely the possibility of market data consumers dropping UDP packets due to network congestion, slow hardware or software, and so on. When that happens, the order book that the trading client is maintaining is incorrect since they might have lost an update corresponding to a new order being added, an order being modified or canceled, and so on. This is the problem that the snapshot multicast streams solve.
There are generally additional synchronization mechanisms available on the market data publisher to deal with rare packet drops over UDP. 

> **Book — assumptions and methodology**
>
> The market data protocol represents the format of the messages that the market data publisher publishes over the UDP (or in some cases TCP) protocol. FIX Adapted for STreaming (FAST) is the most well-known and popular messaging format for market data that is currently used by a lot of electronic trading exchanges. There are other protocols, such as ITCH, PITCH, Enhanced Order Book Interface (EOBI), Simple Binary Encoding (SBE), and many others, but for the purposes of this book, we will create a simple custom binary protocol such as EOBI or SBE that we will use.

###### Market update messages

These are the different kinds of messages the *Market Data Publisher* shares:

| Message type | Purpose | Example |
|---|---|---|
| **Market State Changes** | Communicates changes in the market's operating state. | Market opens, closes or halts trading. |
| **Instrument Updates** | Communicates information about tradable instruments and their specifications. | Tick size, minimum price increment, new instruments. |
| **Order Add** | Notifies participants that a new passive order entered the order book. | Buy 100 shares at $11.90. |
| **Order Modify** | Notifies participants that an existing order's price or quantity changed. | Order quantity reduced from 100 to 50 shares. |
| **Order Delete** | Notifies participants that an existing order was removed from the order book. | An order was cancelled or fully executed. |
| **Trade Messages** | Notifies participants that a transaction occurred between buyers and sellers. | 50 shares traded at $12.00. |
| **Market Statistics** | Communicates aggregated information about an instrument's trading activity. | Trading volume, opening price, daily high and low, open interest. |

<img width="1203" height="753" alt="DATA_CONSUMER" src="https://github.com/user-attachments/assets/a0ef9100-9847-4c92-a12e-3d11ad0833f8" />

**The fundamental distinction:**

- Order updates: What people are willing to buy or sell — changes to available liquidity.

  - Order Add: Typical attributes here are instrument-id, order-id, price, side, quantity, and priority. The priority field here is used to specify the position of the order in the FIFO queue of orders at that price.
  - Order Delete: The important attributes here are instrument-id and order-id to specify the order being deleted from the order book. 
  - Order Modify: In most cases (except when the order quantity is reduced), a new order priority value will be assigned for Order Modify events.

- Trade messages: What people actually bought or sold — executed transactions.

  Generally, the attributes here are instrument-id, side of the aggressive order, execution price of the trade, and the traded quantity. 
  Generally, when trades happen, the exchange also publishes as many Order Delete, Order Modify, and Order Add messages 
  as needed to communicate information about which orders were fully and/or partially executed and need to be removed from the book or modified to reflect the new state of the order book.

- Instrument updates: What can be traded and under which specifications.

  Some messages here include:
  The *minimum price increment* is the minimum price difference in order prices.
  The *tick size value* is the amount of money made or lost when we buy and sell at prices that are apart by a single minimum price increment.
  The *tick size multiplier*: Very often, for products such as stocks, Exchange Traded Fund (ETFs), and so on, the tick size multiplier is just 1, meaning the profit or loss is simply the sell price minus the buy price for a pair of trades.
   But for some leveraged products such as futures, options, and so on, this tick size multiplier can be something other than 1, and the final profit or loss is computed as follows:

  ```
  ((sell-price – buy-price) / min-price-increment) * trade-qty * tick-size.
  ```

- Market state changes: When trading is permitted.
- Market statistics: A summary of market activity.

###### Incremental and snapshot streams

Usually, the exchange market data streams are broken down into two major groups – snapshot streams and incremental streams. 
The incremental market data stream assumes that the market participant already has the correct view of the limit order book maintained by the matching engine, and this stream only publishes incremental updates to the previous state of the order book.
This means that this stream is much lower in bandwidth requirements since it publishes only incremental updates to the book. 
Typically, under normal operating conditions, it is expected that market participants only be subscribed to the incremental streams to maintain the correct state of the order book.

<a id="snapshot-synthesizer"></a>

###### Snapshot Synthesizer

A component of the Market Data Publisher.
The snapshot synthesizer consumes the encoded market date updates published by the market data protocol encoder, synthesizes the latest snapshot of the limit order book, and publishes the snapshot periodically to the snapshot multicast stream. 
The important point here is that the snapshot synthesis does not interfere with the incremental stream publishing so that incremental updates to the order book can be published as quickly as possible. 
It is a separate thread of execution, and the sole responsibility here is to generate an accurate snapshot of the order book based on the incremental updates.
This component also adds the correct sequence information on the snapshot updates to facilitate synchronization at the client’s end before publishing it on the snapshot UDP multicast stream. 
What this means is that in the snapshot messages it sends out, it will provide the last sequence number from the incremental stream that was used to synthesize this snapshot message. 
This is important because the downstream market data consumer clients can use this sequence number of the last update in the incremental stream to perform successful synchronization/catch-up.
Another thing to understand is that the low-latency criteria that apply to the other components in our system do not apply here since this is a delayed and sub-sampled stream of information anyway.

> **Book — assumptions and methodology**
>
> Simplification: For our snapshot synthesizer component, we will also use the UDP protocol to keep it simple, but in practice, this is often a combination of TCP and UDP protocols.

<a id="exchange-architecture"></a>

#### Architecture

> **Book — exchange architecture:** These notes describe the book’s exchange-side implementation, not the client-side project. The memory and latency considerations are still useful when designing our own components.

- In our system, the matching engine, the market data publisher, and the order gateway server will be independent threads. This is intentional so that each one of these components can operate independently, and during periods of bursts in market activity, the entire system can achieve maximum throughput. Also, there are other tasks that each component needs to perform – for example, the order gateway server must maintain connectivity with all market participants, even when the matching engine is busy. Similarly, let us assume the market data publisher is busy sending out market data on the network; we do not want the matching engine or the order gateway server to slow down. We already saw how to create threads, set affinity on them, and assign tasks for them to do in the previous chapter, Building the C++ Building Blocks for Low-Latency Applications, in the C++ threading for multi-threaded low-latency applications section.
- Since the matching engine, the order gateway server, and the market data publisher are all different threads, here we find a perfect case for a lock-free queue. We will use the lock-free FIFO queue
- One other particularly important consideration here is that the data structures we use and the order objects themselves must avoid dynamic memory allocations and copy as little data around as possible. This implies making heavy use of memory pools.
- For low-latency market participants, packet drops on the UDP stream are expected to be rare because typically, the network connection to the exchange and switches along the way have a large bandwidth capacity and low switching latencies.
- Additionally, the participants invest resources into procuring and installing super-fast servers, building low-latency market data consumer software, and using special Network Interface Cards (NICs) to handle large volumes of market data.

