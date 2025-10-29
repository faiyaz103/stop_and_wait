#include "sender.h"
#include <string> // For std::to_string and std::string

Define_Module(Sender);

void Sender::initialize()
{
    // Read parameters
    timeout = (simtime_t)par("timeout");
    totalPacketsToSend = par("totalPacketsToSend");

    // Initialize state
    sequenceToSend = 0;
    packetsSent = 0;
    isWaitingForAck = false;
    timeoutEvent = new cMessage("timeoutEvent");

    EV << "Sender initialized." << endl;

    // Start by sending the first packet
    sendDataPacket();
}

void Sender::sendDataPacket()
{
    // Create new data packet
    currentPacket = new SawPacket("data");
    currentPacket->setKind(DATA_PACKET);
    currentPacket->setSequenceNumber(sequenceToSend);

    // *** FIX: Create std::string and use .c_str() ***
    std::string payload = "This is data packet " + std::to_string(packetsSent);
    currentPacket->setPayload(payload.c_str());

    EV << "Sending DATA (seq=" << sequenceToSend << ")" << endl;

    // Send a copy and start the timer
    send(currentPacket->dup(), "out");
    scheduleAt(simTime() + timeout, timeoutEvent);
    isWaitingForAck = true;
}

void Sender::handleMessage(cMessage *msg)
{
    if (msg == timeoutEvent) {
        // Timer expired, retransmit
        EV << "Timeout! Resending DATA (seq=" << sequenceToSend << ")" << endl;
        send(currentPacket->dup(), "out");
        scheduleAt(simTime() + timeout, timeoutEvent);
    }
    else {
        // Must be an ACK packet
        SawPacket *ack = check_and_cast<SawPacket *>(msg);

        if (ack->getKind() == ACK_PACKET) {
            if (ack->getSequenceNumber() == sequenceToSend) {
                // Correct ACK received
                EV << "Correct ACK (seq=" << ack->getSequenceNumber() << ") received." << endl;

                // Stop the timer
                cancelEvent(timeoutEvent);
                isWaitingForAck = false;

                // Prepare to send the next packet
                sequenceToSend = 1 - sequenceToSend; // Flip sequence
                packetsSent++;

                if (packetsSent < totalPacketsToSend) {
                    // Send the next packet
                    sendDataPacket();
                }
                else {
                    EV << "All " << totalPacketsToSend << " packets sent and acknowledged. Simulation done." << endl;
                }
            }
            else {
                // Duplicate or old ACK, ignore it
                EV << "Duplicate ACK (seq=" << ack->getSequenceNumber() << ") received, ignoring." << endl;
            }
        }

        delete ack; // We are done with the ACK
    }
}

void Sender::finish()
{
    // Clean up
    if (timeoutEvent->isScheduled()) {
        cancelEvent(timeoutEvent);
    }
    delete timeoutEvent;
    delete currentPacket;
}

