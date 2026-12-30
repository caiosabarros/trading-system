A FeatureEngine, which will be used to compute simple and complex features/signals that drive the trading strategy decisions
A PositionKeeper, which will receive executions and compute important measures such as position, PnLs, traded volumes, and more
An OrderManager, which will be used by the strategies to send orders, manage them, and update these orders when there are updates
A RiskManager to compute and check the market risk that a trading strategy is attempting to take on, as well as the risk it has realized
