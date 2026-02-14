Source IP address
Source Port

Destination IP   -> PUBLIC IP for Packet coming from outside network
Destination port

Protocol (TCP/UDP)

After Router (After NAT)

NAT Source IP
NAT Source Port
(NAT Address)

Protocol Number of
TCP = 6
UDP = 17

*/

/*
NAT demonstration.
1. View NAT table
2. Outgoing NAT
3. Incoming NAT
4. Exit
Enter your choice: 2
Enter the Source IP: 192 168 1 10
Enter Source Port: 2019
Enter the Destination IP: 140 24 6 29
Enter Destination Port: 443
Enter the Protocol (TCP: 6 / UDP: 17): 6
Entry Added.
NAT demonstration.
1. View NAT table
2. Outgoing NAT
3. Incoming NAT
4. Exit
Enter your choice: 2
Enter the Source IP: 192 168 2 20
Enter Source Port: 2000
Enter the Destination IP: 140 24 6 29
Enter Destination Port: 443
Enter the Protocol (TCP: 6 / UDP: 17): 17
Entry Added.
NAT demonstration.
1. View NAT table
2. Outgoing NAT
3. Incoming NAT
4. Exit
Enter your choice: 1
                        Inside                  Outside
Src IP : Src Port        Dest IP : Dest Port     NAT IP : NAT Port       Protocol
192.168.2.20 : 2000     140.24.6.29 : 443       200.0.0.19 : 40001      17
                        Inside                  Outside
Src IP : Src Port        Dest IP : Dest Port     NAT IP : NAT Port       Protocol
192.168.1.10 : 2019     140.24.6.29 : 443       200.0.0.19 : 40000      6

PACKET from Outside:
src : 140.24.6.29 : 30000
dest : 200.0.0.19 : 40001 -> 192.168.2.20 : 2000
