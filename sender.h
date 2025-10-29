#ifndef __STOP_AND_WAIT_SENDER_H_
#define __STOP_AND_WAIT_SENDER_H_

#include <omnetpp.h>
#include "packet_m.h" // Include the generated message file

using namespace omnetpp;

class Sender : public cSimpleModule
{
  protected:
    // Override OMNeT++ lifecycle methods
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;

    // Declare the private helper function
    virtual void sendDataPacket();

  private:
    // Parameters
    simtime_t timeout;
    int totalPacketsToSend;

    // State variables
    int sequenceToSend;
    int packetsSent;
    bool isWaitingForAck;

    // Message pointers
    cMessage *timeoutEvent;
    SawPacket *currentPacket; // To store the packet we are waiting on
};

#endif

