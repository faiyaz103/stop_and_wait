#ifndef __STOP_AND_WAIT_RECEIVER_H_
#define __STOP_AND_WAIT_RECEIVER_H_

#include <omnetpp.h>
#include "packet_m.h" // Generated from packet.msg

using namespace omnetpp;

#define DATA_PACKET 0
#define ACK_PACKET 1

class Receiver : public cSimpleModule
{
  private:
    int sequenceExpected; // Expected sequence number (0 or 1)
    int packetsReceived;  // Total number of *new* packets received

    // Helper function to create and send an ACK
    void sendAck(int seqNum);

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
};
#endif
