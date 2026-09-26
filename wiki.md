Here is exactly how and where each of those three points is implemented in your project, complete with the specific code snippets you wrote. 

---

### 1. "Developed object-oriented C++ simulation modules... by extending the OMNeT++ class hierarchy..."

**How it's implemented:** 
In C++, "extending a class hierarchy" means using inheritance. You created your own custom objects (`Sender` and `Receiver`) that inherit all the underlying simulation capabilities from OMNeT++'s base class called `cSimpleModule`. You then applied polymorphism by `override`-ing the base class's virtual methods.

**Where it is in the code (`sender.h` & `receiver.h`):**
```cpp
// You are inheriting from the OMNeT++ base class 'cSimpleModule'
class Sender : public cSimpleModule 
{
  protected:
    // You are overriding the virtual lifecycle methods of the parent class
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
    // ...
};
```

---

### 2. "Implemented event-driven state machines... to handle asynchronous message passing, scheduled timeout events, and conditional logic..."

**How it's implemented:**
*   **Event-Driven:** Instead of a continuous loop running your code, your program sits idle until the OMNeT++ engine fires an event, triggering your `handleMessage` function. 
*   **State Machine:** Because the function runs, finishes, and waits for the next event, you use class member variables (`sequenceExpected`, `sequenceToSend`) to "remember" the state of the protocol between events.
*   **Scheduled Timeouts & Validation:** You explicitly program the simulation to wake up in the future, and use `if/else` logic to validate data integrity.

**Where it is in the code (`sender.cc` & `receiver.cc`):**
```cpp
// --- STATE MACHINE ---
// Remembering state across different asynchronous events
sequenceToSend = 1 - sequenceToSend; // Flipping state between 0 and 1
isWaitingForAck = true;

// --- ASYNCHRONOUS EVENTS & TIMEOUTS ---
// Scheduling an event to happen in the future (the timeout)
scheduleAt(simTime() + timeout, timeoutEvent);

// Reacting to that asynchronous event when it fires
if (msg == timeoutEvent) {
    EV << "Timeout! Resending DATA..." << endl;
    send(currentPacket->dup(), "out");
}

// --- CONDITIONAL DATA VALIDATION ---
// Validating that the data isn't corrupted
if (pkt->hasBitError()) {
    EV << "Corrupted packet received (bit error), discarding." << endl;
    delete pkt; 
    return;
}
```

---

### 3. "Managed dynamic memory and object lifecycles... utilizing safe pointer casting (`check_and_cast`)."

**How it's implemented:**
In C++, you are responsible for managing the memory of objects created on the heap. You dynamically allocate memory for your packets and timers using `new`, and you are careful to destroy them using `delete` when they are no longer needed to prevent memory leaks. Furthermore, because OMNeT++ passes generic message pointers around, you use a specialized, safe casting function to convert them to your custom classes.

**Where it is in the code (`sender.cc` & `receiver.cc`):**
```cpp
// --- DYNAMIC MEMORY ALLOCATION ---
// Allocating memory on the heap for custom objects
timeoutEvent = new cMessage("timeoutEvent");
SawPacket *ack = new SawPacket("ack");

// --- OBJECT LIFECYCLES (CLEANUP) ---
// Ensuring memory is freed after a packet is processed
delete ack; 
delete data;

// Cleaning up pending objects when the simulation ends
void Sender::finish() {
    delete timeoutEvent;
    delete currentPacket;
}

// --- SAFE POINTER CASTING ---
// Safely converting a generic cMessage pointer into your specific SawPacket type.
// If 'msg' isn't actually a SawPacket, check_and_cast throws a safe error instead of crashing.
SawPacket *ack = check_and_cast<SawPacket *>(msg);
``` 

If an interviewer asks you to elaborate on your CV, you can point directly to these specific files and logic blocks to prove your C++ competency.