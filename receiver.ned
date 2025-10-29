package stop_and_wait;

//
// The Receiver module. Receives data and sends ACKs.
// It handles duplicate packets.
//
simple Receiver
{
    parameters:
        // No parameters needed for receiver
    gates:
        input in;  // For receiving DATA
        output out; // For sending ACKs
}
