# Stop and Wait ARQ Simulation

This project is a discrete-event simulation of the **Stop and Wait Automatic Repeat reQuest (ARQ)** protocol. The simulation models a basic network architecture comprising a **Sender** and a **Receiver** node, connected via a simulated communication channel that introduces propagation delay, data rate limitations, and random packet loss (bit errors).

## Tech Stack and Tools

<table>
  <thead>
    <tr>
      <th>Category</th>
      <th>Technology / Tool</th>
      <th>Description</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td>Framework</td>
      <td><a href="https://omnetpp.org/">OMNeT++</a></td>
      <td>Simulation environment and class library</td>
    </tr>
    <tr>
      <td rowspan="2">Language</td>
      <td><strong>C++</strong></td>
      <td>Used for the behavioral implementation of the simulation modules (<code>sender.cc</code>, <code>sender.h</code>, <code>receiver.cc</code>, <code>receiver.h</code>)</td>
    </tr>
    <tr>
      <td><strong>NED (Network Description)</strong></td>
      <td>Used to define the network topology and module interfaces (<code>network.ned</code>, <code>sender.ned</code>, <code>receiver.ned</code>, <code>package.ned</code>)</td>
    </tr>
    <tr>
      <td rowspan="2">Tool</td>
      <td><strong>OMNeT++ Message Compiler (<code>opp_msgc</code>)</strong></td>
      <td>Translates message definitions (<code>packet.msg</code>) into C++ classes (<code>packet_m.h</code>/<code>packet_m.cc</code>)</td>
    </tr>
    <tr>
      <td><strong>Makefile System (<code>opp_makemake</code>)</strong></td>
      <td>Generates the <code>Makefile</code> to compile the C++ codebase into an executable simulation</td>
    </tr>
  </tbody>
</table>

## Network Architecture: Point-to-Point (P2P)
```mermaid
graph LR
    subgraph StopAndWaitNetwork
        Sender((Sender))
        Receiver((Receiver))
        
        Sender -- "out (DatarateChannel)" --> Receiver
        Receiver -- "out (DatarateChannel)" --> Sender
    end
```

## Protocol Flow: Stop-and-Wait ARQ
```mermaid
sequenceDiagram
    participant S as Sender
    participant R as Receiver

    Note over S,R: Normal Operation
    S->>R: DATA (seq=0)
    activate S
    Note right of S: Starts Timeout Timer
    R-->>S: ACK (seq=0)
    deactivate S
    Note right of S: Timer Cancelled
    
    Note over S,R: Packet Loss / Corruption
    S->>R: DATA (seq=1)
    activate S
    Note right of R: Packet lost or corrupted (hasBitError)
    Note right of S: Timer Expires!
    S->>R: DATA (seq=1) [Retransmission]
    R-->>S: ACK (seq=1)
    deactivate S
    
    Note over S,R: ACK Loss
    S->>R: DATA (seq=0)
    activate S
    R-->>S: ACK (seq=0)
    Note left of R: ACK lost in channel
    Note right of S: Timer Expires!
    S->>R: DATA (seq=0) [Retransmission]
    Note right of R: Duplicate received
    R-->>S: ACK (seq=0) [Resend ACK]
    deactivate S
```

## Protocol Mechanism:
- **Sender:** 
  - Transmits a single data packet and starts a timer.
  - Waits for an Acknowledgment (ACK) from the receiver.
  - If a valid ACK is received within the timeout period, it transmits the next packet.
  - If the timer expires (timeout) before receiving an ACK, the sender retransmits the same packet.
  - Uses an alternating sequence number (0 and 1) for consecutive packets.
- **Receiver:**
  - Listens for incoming data packets from the channel.
  - Inspects packets for data corruption. Corrupted packets are discarded.
  - If a packet is correctly received and has the expected sequence number, the receiver sends an ACK back to the sender and flips its expected sequence number.
  - If a duplicate packet is received (e.g., because the previous ACK was lost), the receiver re-acknowledges the last successfully received packet.


## Inputs and Outputs

### Inputs
The simulation is driven by network parameters configured in the `omnetpp.ini` file:
- `StopAndWaitNetwork.senderTimeout`: Duration the sender waits before retransmitting (default: `0.5s`).
- `StopAndWaitNetwork.totalPackets`: Total number of data packets the sender will transmit (default: `10`).
- `StopAndWaitNetwork.channelDelay`: The propagation delay of the communication channel (default: `0.1s`).
- `StopAndWaitNetwork.channelDatarate`: The bandwidth/data rate of the channel (default: `1Mbps`).
- `StopAndWaitNetwork.channelError`: The Packet Error Rate (PER), representing the probability of a packet being corrupted during transmission (default: `0.1` or 10%).

### Outputs
- **Console / GUI Logs:** During the simulation run, both `Sender` and `Receiver` modules generate detailed event logs tracing the protocol's execution (e.g., `"Sending DATA"`, `"Timeout! Resending DATA"`, `"Corrupted packet received"`, `"Correct ACK received"`).
- **Simulation Results:** OMNeT++ automatically generates scalar and vector data inside the `results/` directory based on the execution run, which can be analyzed using the OMNeT++ IDE.
