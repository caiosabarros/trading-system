# Order Gateway Server

1. Structure
<br>
<img width="934" height="447" alt="ORDER_GATEWAY" src="https://github.com/user-attachments/assets/dc0930a9-81aa-4a3b-8ca2-2fa728f82fb8" />


## Practical

One note here is that in a realistic setup, the exchange will send a reject back to the client if it receives a request on an incorrect socket or if there is a sequence number mismatch, to notify them of the error.

We have omitted that here for simplicity’s sake, but it is not difficult to add if needed. If we have made it this far in the execution of this loop, then we increment the next expected sequence number on the next OMClientRequest for this client and forward this request to the FIFO sequencer data member. One important thing to note here is that we also forward rx_time, which is the software receive time of this TCP packet, to the FIFO sequencer since it will need that information to sequence the requests correctly.

## FIFO

FIFO sequencer component, which is responsible for maintaining fairness from the perspective of processing client requests. It does this by making sure that requests received across different TCP connections are processed in the exact order in which they were received in the order gateway server.
The FIFO sequencer subcomponent in the order gateway server is responsible for making sure that client requests are processed in the order of their arrival time. This is necessary because the order gateway server reads and dispatches client requests from different TCP connections, which arrive at different times.

