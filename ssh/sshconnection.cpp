#include <libssh/libssh.h>
#include "sshconnection.hpp"
#include <iostream>
#include <string>
#include <cstdlib>
void sshconnection::setPrivateKey(const std::string& path)
{
	privateKeyPath = path;
}

int main(int argc, char* argv[])
{
sshconnection connection;

	if(!connection.connect())
	{
		std::cerr << "Connection failed lmao\n";
		return 1;
	}
	std::cout << "Connection successful, somehow\n";

	return 0;
}
