package stop_and_wait;

// Add @class(Sender) to link this NED to the C++ class
simple Sender
{
    parameters:
        double timeout @unit(s);
        int totalPacketsToSend;
        @display("p=100,150;i=device/pc");
        @class(Sender); // This tells OMNeT++ to use the Sender C++ class
    gates:
        input in;
        output out;
}

