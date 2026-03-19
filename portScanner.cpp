#include <iostream>
#include <string>

#include <sys/socket.h> // Gives Socket and connect functions

#include <netinet/in.h> /* This gives you struct sockaddr_in. That struct is the container that holds the IP 		
			address and port you want to connect to. Think of it as a delivery address label.*/

#include <arpa/inet.h>  /* Converts IP string into binary format ----  inet_addr()
			secondly converts port number to the byte order ----- htons()*/

#include <unistd.h> /* Gives close() func, for socket, just like closing a file. */

#include <cstring> /* this gives you memset(). We use it to zero out the address struct before filling it in. 
		   Prevents garbage values causing weird bugs.*/
#include <cerrno> // For RST and DROP flag of the connection port(connection acknowledgement.


using namespace std;


string scanPort(string ip, int port)
	{
	
	// Creating a Socket: TCP
	
	int socket_Handler = socket(AF_INET, SOCK_STREAM, 0);
	
	// Error check in creation of socket
	
	if(socket_Handler < 0)
		{
		return "\nFailure in creation, returning";
		}
		
	//Time out
	
	struct timeVal
		{
		long tv_sec; // second precision
		long tv_usec; // millionth second precision
		};
		
	timeval timeout;
	
	timeout.tv_sec = 0;
	timeout.tv_usec = 5000;
	
	
	
	setsockopt(socket_Handler, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
	setsockopt(socket_Handler, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
	
	// IP holder
	
	struct in_addr
		{
		unsigned int s_addr;
		};
	
	
	// Adressing Structure
	
	struct sockaddr_in
		{
		short sin_family;
		unsigned short sin_port;
		struct in_addr sin_addr;
		char sin_zero[8];
		};
	
	sockaddr_in addr;
	
	memset(&addr, 0, sizeof(addr));
	
	addr.sin_family = AF_INET;
	addr.sin_port = htons(port);
	addr.sin_addr.s_addr = inet_addr(ip.c_str());
	
	int result = connect(socket_Handler, (struct sockaddr*)&addr, sizeof(addr));
	
	int Errno = errno;
	
	close(socket_Handler);
	
	if(result == 0)
		return "---OPEN---";
		
	else if(Errno == ETIMEDOUT)
		return "---FILTERED---";
	
	else
		return "---UNKNOWN RESPONSE---";
	}	   
		   
		   
int main() 
	{
	
	string targetIP;
	
	cout<<"\nEnter the target IP Address: ";
	cin >> targetIP;
	int openPorts = 0, filteredPorts = 0;
	int startPort = 1;
	int endPort = 65535;
	
	cout <<"\n======== SCANNING TARGET : <" << targetIP << "> ========\n\n";
	
	for (int port = startPort; port <= endPort; ++port) {

    cout << "\rChecking Port: " << port << "..." << flush;

    string result = scanPort(targetIP, port);

    if (result == "---OPEN---") {
        cout << "\r[OPEN]     Port " << port
             << string(20, ' ') << "\n";
             openPorts++;
    }
    else if (result == "---FILTERED---") {
        cout << "\r[FILTERED] Port " << port
             << string(20, ' ') << "\n";
    	     filteredPorts++;
    }

	}

	cout << "\r" << string(40, ' ') << "\n";
	cout << "\n=========SCAN COMPLETE=========\n";
	cout <<"\nTotal Open ports     : " << openPorts;
	cout <<"\nTotal Filtered ports : " << filteredPorts;
	cout<<"\nRest are closed or unresponsive";

	}

