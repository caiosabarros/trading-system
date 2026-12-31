# Trading Engine

Because of the choice of the Simple Binary Encoding (SBE) protocol, the decoding step is straightforward in our application and does not involve any complicated stream decoding logic. 

Another important responsibility of this component is detecting packet drops on the incremental market data stream and providing mechanisms to recover and synchronize with the market data stream again. This mechanism is also required for trading systems that subscribe to the market data stream after there is a non-empty order book, i.e. after the trading exchange is already open and accepting client orders. Also, this will be required if the trading application needs to be restarted in the middle of the day.

