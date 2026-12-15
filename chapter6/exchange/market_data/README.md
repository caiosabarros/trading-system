## Market Data Publisher

<img width="817" height="413" alt="PUBLISHER" src="https://github.com/user-attachments/assets/8289be11-3205-4eb2-abcb-70cdb4ad8a9f" />

## SnapshotSynthesizer 

SnapshotSynthesizer runs on its own thread separate from the MarketDataPublisher thread to not cause latencies on the component that publishes the incremental market data stream.

For our market data format, we will use the Simple Binary Encoding (SBE) format, which is simply a binary data format.

Remember that we mentioned that market data formats can be of several types and different complexity, for example, the FAST protocol or the SBE protocol.

<br>

<img width="549" height="735" alt="SNAPSHOT_STRUCTURE" src="https://github.com/user-attachments/assets/f9b4d140-fb50-4945-bf6b-285cfcbf5a66" />

Above is a snapshot containing data for three instruments.

The format of a full snapshot message looks like the following:

The first MDPMarketUpdate message is of the MarketUpdateType::SNAPSHOT_START type with seq_num_ = 0 to mark the beginning of the snapshot messages.
Then, for each instrument, we publish the following:
A MDPMarketUpdate message of the MarketUpdateType::CLEAR type to instruct the client to clear their order book before applying the messages that follow
For each order that exists in the snapshot for this instrument, we publish a MDPMarketUpdate message with MarketUpdateType::ADD till we have published the information for all the orders
Finally, we publish a MDPMarketUpdate message of the MarketUpdateType::SNAPSHOT_END type to mark the end of the snapshot messages. One thing to note is that for the SNAPSHOT_START and SNAPSHOT_END messages, we set the OrderId value to be the last incremental sequence number that was used to construct this snapshot. The market participants will use this sequence number to synchronize the snapshot market data stream with the incremental market data stream.
 
Running the main loop
Remember that SnapshotSynthesizer runs on its own thread separate from the MarketDataPublisher thread to not cause latencies on the component that publishes the incremental market data stream. The run() method is the method assigned to the SnapshotSynthesizer thread. 
The only task it performs is checking the snapshot_md_updates_ lock-free queue for new entries, which the MarketDataPublisher sends incremental MDPMarketUpdate messages on. 
For each incremental MDPMarketUpdate message it reads, it calls the addToSnapshot() method we built earlier. 
Additionally, it checks the last_snapshot_time_ variable against the current time obtained from getCurrentTime() to see whether a minute has elapsed. 
If at least a minute has elapsed since the last time a snapshot was published, it calls the publishSnapshot() method to publish a new snapshot. It also remembers the current time as the last time a full snapshot was published
