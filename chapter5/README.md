# Exhange Side

## Order Book

Two things to note here as far as order modification is concerned are as follows:

When orders are modified to reduce the quantity, the priority or position of the order in the queue does not change
When orders are modified to increase the quantity or the price of the order is modified, it has the equivalent effect of canceling the order and sending the order with the new price and quantity values (i.e., a new priority will be assigned to it)

## Components

Each component on the exchange side will be a thread so that when the order book is pressured by high market volatility,
each of the components will not slow the others down.

### Matching Engine

It has a bidirectional (two lock-free queues) with the Gateway server because it needs to consume the incoming bids/asks
and it needs to tell the gateway server the orders that have been modified because of cancellation, repositioning in the order book
because of price or quantity changes - like those notifications I receive when I change orders - stop loss, for example.

It has a one-directional queue with the market data publisher because it sends it the data and it doesn't need to receive any data from the publisher.

Note that FIFO is just one ordering criterion; modern electronic trading markets have different types of matching algorithms, such as Pro Rata and some mix of FIFO and Pro Rata.
Pro Rata is simply a matching algorithm where larger orders get larger fills from aggressive orders regardless of where they are in the FIFO queue. For our matching engine, we will only implement the FIFO matching algorithm.

The matching engine needs to generate a response for order requests and send them back to the order gateway server. Additionally, it also needs to inform the order gateway server about executions that happen on the participant’s orders so that they can be informed about the trades. So, it needs a bi-directional queue, or one queue from the order gateway server to the matching engine and another queue from the matching engine to the order gateway server.

We need to maintain the bids and asks in the correct sorted order on both sides to facilitate efficient matching when aggressive orders come in. We need to be able to efficiently insert and remove orders from the price levels to support operations such as adding, modifying, and deleting orders based on client requests.

### Order Gateway Server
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

Attack Scenario
Quote stuffing: flooding the matching engine's inbound network ports with millions of order-entry, modification, or cancellation messages right before the Market-on-Close (MOC) cutoff to physically congest the network gateway and starve competing participants from getting their orders sequenced before the bell.
This is mitigated (on the exchange side) through: Order-to-Trade Ratio (OTR) fees, Per-Port Message Caps (Throttling), Strict Ingress Timestamping, real-time anomaly detection, etc.

It also has an encoder-decoder compoenent reponsible for translating between the exchange messaging protocol and what the exchange internally uses for its matching engine.
For this book’s purposes, we will have a simple exchange order messaging protocol that uses packed binary structures and has additional information on top of the format the exchange matching engine uses.

### Market Data Publisher

Another communication channel is when the matching engine generates and sends market data updates to reflect the updated state of the limit order book for the public market data publisher component.
The market data network level protocol can be TCP or UDP but generally, the preferred protocol in practice is UDP. 
This design is not without some drawbacks, namely the possibility of market data consumers dropping UDP packets due to network congestion, slow hardware or software, and so on. When that happens, the order book that the trading client is maintaining is incorrect since they might have lost an update corresponding to a new order being added, an order being modified or canceled, and so on. This is the problem that the snapshot multicast streams solve.
There are generally additional synchronization mechanisms available on the market data publisher to deal with rare packet drops over UDP. 
The market data protocol represents the format of the messages that the market data publisher publishes over the UDP (or in some cases TCP) protocol. FIX Adapted for STreaming (FAST) is the most well-known and popular messaging format for market data that is currently used by a lot of electronic trading exchanges. There are other protocols, such as ITCH, PITCH, Enhanced Order Book Interface (EOBI), Simple Binary Encoding (SBE), and many others, but for the purposes of this book, we will create a simple custom binary protocol such as EOBI or SBE that we will use.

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

The fundamental distinction:

- Order updates: What people are willing to buy or sell — changes to available liquidity.
Order Add: Typical attributes here are instrument-id, order-id, price, side, quantity, and priority. The priority field here is used to specify the position of the order in the FIFO queue of orders at that price.
Order Delete: The important attributes here are instrument-id and order-id to specify the order being deleted from the order book. 
Order Modify: In most cases (except when the order quantity is reduced), a new order priority value will be assigned for Order Modify events.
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

#### Snapshot Synthesizer
A component of the Market Data Publisher.
The snapshot synthesizer consumes the encoded market date updates published by the market data protocol encoder, synthesizes the latest snapshot of the limit order book, and publishes the snapshot periodically to the snapshot multicast stream. 
The important point here is that the snapshot synthesis does not interfere with the incremental stream publishing so that incremental updates to the order book can be published as quickly as possible. 
It is a separate thread of execution, and the sole responsibility here is to generate an accurate snapshot of the order book based on the incremental updates.
This component also adds the correct sequence information on the snapshot updates to facilitate synchronization at the client’s end before publishing it on the snapshot UDP multicast stream. 
What this means is that in the snapshot messages it sends out, it will provide the last sequence number from the incremental stream that was used to synthesize this snapshot message. 
This is important because the downstream market data consumer clients can use this sequence number of the last update in the incremental stream to perform successful synchronization/catch-up.
Another thing to understand is that the low-latency criteria that apply to the other components in our system do not apply here since this is a delayed and sub-sampled stream of information anyway.
Simplification: For our snapshot synthesizer component, we will also use the UDP protocol to keep it simple, but in practice, this is often a combination of TCP and UDP protocols.

Usually, the exchange market data streams are broken down into two major groups – snapshot streams and incremental streams. 
The incremental market data stream assumes that the market participant already has the correct view of the limit order book maintained by the matching engine, and this stream only publishes incremental updates to the previous state of the order book.
This means that this stream is much lower in bandwidth requirements since it publishes only incremental updates to the book. 
Typically, under normal operating conditions, it is expected that market participants only be subscribed to the incremental streams to maintain the correct state of the order book.

# Client Side

## Market Data Consumer
Subscribes to, consumes, and decodes the public market data published by the exchange.
It is responsible for subscribing to and consuming the multicast network traffic that the exchange publishes, decoding and normalizing the market data it reads from the exchange protocol to an internal format, and implementing packet drop-related synchronization mechanisms.
Typically, in the interest of load balancing, the exchange groups different trading instruments on different multicast stream addresses. This lets clients choose a subset of all the data that the exchange is publishing, depending on the trading instrument and products that the client is interested in. 
Typically, this involves the clients joining the correct multicast streams, the addresses of which are public information available from the exchange.
The next thing the market data consumer needs to do is convert from the exchange market data protocol into an internal format that the rest of the components in the participant’s system use.
Depending on the exchange market data protocol, this part of the component can vary in complexity and performance latencies. The fastest protocols are the ones where minimal decoding is required, such as EOBI and SBE, which are just binary-packed structures.
What this means is that the market data format is such that decoding the stream just involves reinterpreting the byte stream as the binary-packed structure we expect to find in the stream and is as fast as it gets. More complicated protocols such as FAST generally take longer to decode and normalize.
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

1. Snapshot and incremental stream synchronizer
The market data consumer needs to have a subcomponent that can be used to subscribe to the snapshot stream in addition to being subscribed to the incremental stream.
When a client drops a market data packet from the incremental stream, it does not have the correct view of the limit order book.
In such a scenario, the correct recovery/synchronization procedure is to clear the limit order book, subscribe to the snapshot stream, and wait till a full snapshot of the order book is received. 
Additionally, the updates that continue to come in over the incremental market data stream need to be queued up. 
Once the full snapshot is received and all incremental updates starting from the sequence number of the last update in the snapshot are also queued up and available, we are done. 
At this point, the limit order book is reconstructed from the snapshot stream, and all queued-up incremental updates are applied to this book to synchronize/catch up with the exchange.
At this point, the consumer can stop consuming data from the snapshot stream and leave the snapshot stream, and only consume data from the incremental stream.

2. Market data protocol decoder
This component translates the data from the exchange feed format to the internal format of the trading strategy framework.
This is usually a subset of the fields that the exchange provides and is often normalized across different trading exchanges to make the trading strategy framework independent of exchange-specific details. 
(Book) For our market data consumer infrastructure, we will keep this component quite simple since we will be using a packed binary structure, but as mentioned before, in practice, this can be a much more complicated format such as FAST.


## Trading Engine

The book assumes the following:
- "We will assume the market participants only send limit orders and specify the side of the order, quantity, and price. Limit orders are orders that can only execute at a price that is at, or better than, the price specified by the market participant."
- 

## Order Gateway Client
Connection: It is a TCP client that connects to the exchange’s order gateway server. 
Decoder of Exchange Client Orders Specific Messages: The other task that this component performs is receiving updates from the exchange on this TCP connection, decoding the messages received from the exchange order messaging protocol into a normalized internal format for use by the rest of the system. 
Encoder of Trading Engine Specific Orders: Finally, the order gateway client component is also responsible for taking the order actions requested by the trading framework and encoding them in the order messaging format that the exchange understands and sending it through to the exchange.

Must always maintain a reliable TCP connection to the exchange (for both outgoing and incoming order messages).
In addition to the reliability mechanisms implemented by the TCP networking protocol itself, there usually exists an application-level reliability mechanism implemented by the exchange and the participants. 
This application-level reliability mechanism usually consists of strictly incrementing sequence numbers on the messages sent from exchange to client and from client to exchange.
Additionally, there can be heart-beating mechanisms in place, which are simply messages sent from exchange to client and client to exchange to check whether a connection is still active during periods of low activity.
Additionally, there are mechanisms to authenticate and identify clients when they first connect, and this is usually implemented as a handshake mechanism with user identification and password, and so on. 
There can be additional administrative messages, such as the logon authentication message, and it depends on the exchange and can have a wide range of purposes.

There are two simple components that make up the order gateway client inside the market participant’s trading system:
1. TCP connection manager
2. Order gateway protocol encoder and decoder

1. TCP connection manager:
The order gateway client in a market participant’s trading system oversees connecting to the exchange order gateway server and managing that connection. 
**IN PRACTICE**, a single participant will have multiple connections to the exchange for load balancing, redundancy, and latency reasons. 

2. Order gateway protocol encoder and decoder:
The order messaging format encoder and decoder translate order requests from the internal format that the trading strategy uses to the exchange format and translate order responses and execution notifications from the exchange to an internal format for the strategy framework.
(Book) This component can vary in complexity depending on the exchange format, but for our trading system, we will keep the encoding and decoding complexity low by using a binary-packed structure.


# Architecture
- In our system, the matching engine, the market data publisher, and the order gateway server will be independent threads. This is intentional so that each one of these components can operate independently, and during periods of bursts in market activity, the entire system can achieve maximum throughput. Also, there are other tasks that each component needs to perform – for example, the order gateway server must maintain connectivity with all market participants, even when the matching engine is busy. Similarly, let us assume the market data publisher is busy sending out market data on the network; we do not want the matching engine or the order gateway server to slow down. We already saw how to create threads, set affinity on them, and assign tasks for them to do in the previous chapter, Building the C++ Building Blocks for Low-Latency Applications, in the C++ threading for multi-threaded low-latency applications section.
- Since the matching engine, the order gateway server, and the market data publisher are all different threads, here we find a perfect case for a lock-free queue. We will use the lock-free FIFO queue
- One other particularly important consideration here is that the data structures we use and the order objects themselves must avoid dynamic memory allocations and copy as little data around as possible. This implies making heavy use of memory pools.
- For low-latency market participants, packet drops on the UDP stream are expected to be rare because typically, the network connection to the exchange and switches along the way have a large bandwidth capacity and low switching latencies.
- Additionally, the participants invest resources into procuring and installing super-fast servers, building low-latency market data consumer software, and using special Network Interface Cards (NICs) to handle large volumes of market data.

# Future Features

## Risk Management Engine
