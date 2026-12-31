A FeatureEngine, which will be used to compute simple and complex features/signals that drive the trading strategy decisions
A PositionKeeper, which will receive executions and compute important measures such as position, PnLs, traded volumes, and more
An OrderManager, which will be used by the strategies to send orders, manage them, and update these orders when there are updates
A RiskManager to compute and check the market risk that a trading strategy is attempting to take on, as well as the risk it has realized

## Agressive Trade Quantity Ratio

Picture the ask side of the book. At 100 dollars, Ana is offering 300 shares, and Ben is offering 200. Together, the best ask quantity is 500 shares. 
Now Mia sends a market buy for 200 shares. She’s saying, “Buy now at the best available price.” 
Suppose she buys 200 of Ana’s shares at 100 dollars. The trade size is 200, not the total of buy orders. 
Using the 500 shares that were offered at the best ask, the ratio is 200 over 500, or zero point four. 
Intuitively, that buy took 40 percent of the shares available at the nearest selling price. 
It’s a quick measure of how forceful that buy was relative to what was sitting there to absorb it.

We are simply trying to quantify the trade pressure with this feature that we are computing.

Assuming we get an execution for buying 10 at 100.0, we must update open_vwap, VWAP on the BUY side, 
and the new position, as shown here. No changes need to be made to the unreal PnL yet

Assuming we get another execution for buying 10 at 90.0, our old position was 10 and the new position will be 20. The open_vwap property for BUY now gets 10 * 90 added to the previous 1,000 and becomes 1,900. The VWAP column for the open long/positive position is 95, which can be computed by dividing 1,900 (BUY open_vwap) by 20 (new position). We compute the unreal PnL by using a VWAP of 95 and the latest execution price of 90 and multiplying the difference of -5 by the position of 20 to get -100. We have a negative unrealized PnL because our long/positive position’s VWAP is higher than current market prices.

This is basically because the current price is $90 and we'd bought half of the portfolio at $100.
The $10 price drop means that we're losing $5 dolars on every position, as half our positions lost $10.

## Position and PnL Tracking

| Variable | Description |
|---|---|
| Position – old | This is the position before the current execution message is processed. |
| Position – new | This will be the new position after processing the current execution message. |
| open_vwap – BUY | This is the sum of the products of execution price and execution quantity for buy executions only. |
| open_vwap – SELL | This is the sum of the products of execution price and execution quantity for sell executions only. |
| VWAP – BUY | This is the actual VWAP of the current long/positive position, represented in units of price and not price x quantity. |
| VWAP – SELL | This is the actual VWAP of the current short/negative position, represented in units of price and not price x quantity. |
| PnL – real | This is the realized PnL after processing this execution. |
| PnL – unreal | This is the unrealized PnL for the open position after processing this execution. |

### Execution 1: BUY 10 at 100.0

Assuming we get an execution for buying 10 at 100.0, we must update open_vwap, VWAP on the BUY side, and the new position, as shown here. No changes need to be made to the unreal PnL yet:

| Position (old) | Position (new) | open_vwap (BUY) | open_vwap (SELL) | VWAP (BUY) | VWAP (SELL) | PnL (real) | PnL (unreal) |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 0 | 10 | 1000.0 | 0.0 | 100.0 | 0.0 | 0.0 | 0.0 |

### Execution 2: BUY 10 at 90.0

Assuming we get another execution for buying 10 at 90.0, our old position was 10 and the new position will be 20. The open_vwap property for BUY now gets 10 * 90 added to the previous 1,000 and becomes 1,900.

The VWAP column for the open long/positive position is 95, which can be computed by dividing 1,900 (BUY open_vwap) by 20 (new position).

We compute the unreal PnL by using a VWAP of 95 and the latest execution price of 90 and multiplying the difference of -5 by the position of 20 to get -100.

We have a negative unrealized PnL because our long/positive position’s VWAP is higher than current market prices (represented by the latest execution price):

| Position (old) | Position (new) | open_vwap (BUY) | open_vwap (SELL) | VWAP (BUY) | VWAP (SELL) | PnL (real) | PnL (unreal) |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 10 | 20 | 1900.0 | 0.0 | 95.0 | 0.0 | 0.0 | -100.0 |

### Execution 3: SELL 10 at 92.0

Now, let’s assume we get a sell execution for selling 10 at 92. Our old position of 20 will be reduced to 10. Our open_vwap and VWAP on the BUY side do not change since this was a sell execution.

Since we closed 10 out of our long/positive 20 positions, we will have some realized PnL and the remaining 10 long/positive positions will have some unrealized PnL based on the execution price of this latest execution.

The realized PnL is computed using the sell execution price of 92, the VWAP property of the long/positive position, which is 95, and the execution quantity of 10 to yield a realized PnL of (92 - 95) * 10 = -30.

In this case, the unrealized PnL is also the same since there is a long/positive 10 position left:

| Position (old) | Position (new) | open_vwap (BUY) | open_vwap (SELL) | VWAP (BUY) | VWAP (SELL) | PnL (real) | PnL (unreal) |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 20 | 10 | 1900.0 | 0.0 | 95.0 | 0.0 | -30.0 | -30.0 |

## Risk Manager

The RiskManager component tracks the active order quantities that a trading strategy has in the market through the same OrderManager instance that a trading strategy uses. 
It also tracks the positions and realized and unrealized PnLs using the PositionKeeper instance, which tracks the trading strategy’s positions and PnLs. 
It checks that the strategy stays within its assigned risk limits. 
If the trading strategy goes past its risk limits, such as if it loses more money than it’s allowed, tries to send an order larger than it’s allowed, or builds a position larger than it’s allowed, it prevents it from trading.

To keep our RiskManager simple, we will only implement risk checks on the maximum allowed order size, the maximum allowed position, and the maximum allowed loss for each trading instrument in the client’s trading system.
