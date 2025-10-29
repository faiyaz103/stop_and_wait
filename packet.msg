cplusplus {{
#include <string>
}}

// Enum for packet types, accessible in C++
// This replaces the old #define directives
enum PacketKind {
    DATA_PACKET = 0;
    ACK_PACKET = 1;
};

class SawPacket extends cPacket
{
    int sequenceNumber;
    int kind @enum(PacketKind); // Use the enum
    string payload;
}

