For our market data format, we will use the Simple Binary Encoding (SBE) format, which is simply a binary data format.

Remember that we mentioned that market data formats can be of several types and different complexity, for example, the FAST protocol or the SBE protocol.

<br>

<Picture>

Above is a snapshot containing data for three instruments.

The format of a full snapshot message looks like the following:

The first MDPMarketUpdate message is of the MarketUpdateType::SNAPSHOT_START type with seq_num_ = 0 to mark the beginning of the snapshot messages.
Then, for each instrument, we publish the following:
A MDPMarketUpdate message of the MarketUpdateType::CLEAR type to instruct the client to clear their order book before applying the messages that follow
For each order that exists in the snapshot for this instrument, we publish a MDPMarketUpdate message with MarketUpdateType::ADD till we have published the information for all the orders
Finally, we publish a MDPMarketUpdate message of the MarketUpdateType::SNAPSHOT_END type to mark the end of the snapshot messages. One thing to note is that for the SNAPSHOT_START and SNAPSHOT_END messages, we set the OrderId value to be the last incremental sequence number that was used to construct this snapshot. The market participants will use this sequence number to synchronize the snapshot market data stream with the incremental market data stream.
 
