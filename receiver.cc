#include "receiver.h"

Define_Module(Receiver);

void Receiver::initialize()
{
    sequenceExpected = 0;
    packetsReceived = 0;
    EV << "Receiver initialized, waiting for seq 0." << endl;
}

void Receiver::sendAck(int seqNum)
{
    SawPacket *ack = new SawPacket("ack");
    ack->setKind(ACK_PACKET);
    ack->setSequenceNumber(seqNum);
    EV << "Sending ACK (seq=" << seqNum << ")" << endl;
    send(ack, "out");
}

void Receiver::handleMessage(cMessage *msg)
{
    // Receiver doesn't expect self-messages (timers).
    if (msg->isSelfMessage()) {
        EV << "Error: Received unexpected self-message (timer)." << endl;
        delete msg;
        return;
    }

    // It's not a self-message, so it must be a packet from the channel.
    // Cast to cPacket to check for corruption.
    cPacket *pkt = check_and_cast<cPacket *>(msg);

    // CORRECTED: Use hasBitError() to check for corruption
    if (pkt->hasBitError()) {
        EV << "Corrupted packet received (bit error), discarding." << endl;
        delete pkt; // Drop the packet
        return;     // We simply wait for the sender to timeout and retransmit
    }

    // It's not corrupted. Now it's safe to cast to our specific packet type.
    SawPacket *data = check_and_cast<SawPacket *>(pkt);

    if (data->getKind() == DATA_PACKET) {
        if (data->getSequenceNumber() == sequenceExpected) {
            // Correct packet received
            EV << "DATA (seq=" << data->getSequenceNumber() << ") received. Payload: " << data->getPayload() << endl;

            sendAck(sequenceExpected); // Send ACK for this packet

            // Update state
            sequenceExpected = 1 - sequenceExpected; // Flip expected sequence
            packetsReceived++;
        }
        else {
            // Duplicate packet received
            EV << "Duplicate DATA (seq=" << data->getSequenceNumber() << ") received. Resending ACK for (seq=" << (1 - sequenceExpected) << ")" << endl;

            // Resend ACK for the *last* correctly received packet
            sendAck(1 - sequenceExpected);
        }
    }

    delete data; // We are done with the data packet
}

void Receiver::finish()
{
    EV << "Receiver simulation finished. Total new packets received: " << packetsReceived << endl;
}

