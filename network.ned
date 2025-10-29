package stop_and_wait;

import ned.DatarateChannel;

//
// The network consists of a Sender and a Receiver,
// connected by a channel that can lose packets.
//
network StopAndWaitNetwork
{
    parameters:
        double channelDelay @unit(s) = 0.1s;
        double channelDatarate @unit(bps) = 1Mbps;
        double channelError = 0.1; // 10% packet loss (via Packet Error Rate)
        double senderTimeout @unit(s) = 0.5s; // Must be > 2 * channelDelay
        int totalPackets = 10; // Total packets to send
    submodules:
        sender: Sender {
            parameters:
                timeout = parent.senderTimeout;
                // FIX: Corrected typo from totalPackETS to totalPacketsToSend
                totalPacketsToSend = parent.totalPackets;
                @display("p=100,150;i=device/pc");
        }
        receiver: Receiver {
            parameters:
                @display("p=400,150;i=device/server");
        }
    connections:
        // Channel with delay and packet loss
        // FIX: Use 'parent.' to access network-level parameters for the channel
        sender.out --> DatarateChannel {
            delay = parent.channelDelay;
            datarate = parent.channelDatarate;
            per = parent.channelError; // Packet Error Rate
        } --> receiver.in;

        // FIX: Use 'parent.' to access network-level parameters for the channel
        receiver.out --> DatarateChannel {
            delay = parent.channelDelay;
            datarate = parent.channelDatarate;
            per = parent.channelError;
        } --> sender.in;
}

