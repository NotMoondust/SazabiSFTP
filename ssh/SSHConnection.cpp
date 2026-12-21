#include "sshconnection.hpp"
#include <libssh/libssh.h>
#include <iostream>
#include <filesystem>
#include <cstdlib>
#include <string>

sshconnection::sshconnection()
{
    session = ssh_new();
}

sshconnection::~sshconnection()
{
    disconnect();
}

bool sshconnection::connect() {
	const char* home = std::getenv("HOME");

if (home != nullptr);
{
    privateKeyPath =
    std::filesystem::path(home) / ".ssh" / "id_ed25519";
}

	if (session == nullptr)
	{
		std::cerr << "Faield to initialize SSH session. \n";
		return 0;
	}

	const char* hostname = "insert ip or domain here";
	const char* username = "insert username here";
	int port = 22;

	ssh_options_set(session, SSH_OPTIONS_HOST, hostname);
	ssh_options_set(session, SSH_OPTIONS_USER, username);
	ssh_options_set(session, SSH_OPTIONS_PORT, &port);

	std::cout << "Connecting to " << hostname << "...\n";

	char* known_hosts = nullptr;

	ssh_options_get(session, SSH_OPTIONS_KNOWNHOSTS, &known_hosts);

	if (known_hosts != nullptr)
	{
    	std::cout << "Known hosts file: " << known_hosts << '\n';
   	ssh_string_free_char(known_hosts);
	}

	if (ssh_connect(session) != SSH_OK)
	{
		std::cerr << "Connection failed: " << ssh_get_error(session) << '\n';

		ssh_free(session);
		return 0;
	}
	std::cout << "SSH connection established, holy fuck this worked. \n";

	ssh_key key = nullptr;

	int result = ssh_pki_import_privkey_file(
    	privateKeyPath.c_str(),
	    passphrase.c_str(),
        nullptr,
    	nullptr,
    	&key
	);
	
	std::cout << "private key import result: " << result << '\n';
	
	if (result != SSH_OK)
	{
    		std::cerr << "Could not load private key.\n";
			return 0;
	}
	else
	{
    std::cout << "Private key loaded successfully!\n";
	}

	//verify the fucker
	enum ssh_known_hosts_e host_state = ssh_session_is_known_server(session);
	if (host_state != SSH_KNOWN_HOSTS_OK)
	{
		std::cerr << "Host key verfication failed. good fucking job \n";
		ssh_disconnect(session);
		ssh_free(session);
		return 0;
	}

	std::cout << "Host key verified.\n";
	
	enum ssh_known_hosts_e state = ssh_session_is_known_server(session);

	std::cout << "Host key state: " << state << '\n';

	//more authenticating
	int auth_result = ssh_userauth_publickey(session, nullptr, key);

	if (auth_result != SSH_AUTH_SUCCESS)
	{
		std::cerr << "authentication failed" << ssh_get_error(session) << '\n';

		ssh_disconnect(session);
		ssh_free(session);
		return 0;
	}

	std::cout << "Authentication successful. \n";
	std::cout << "connected to server successfully, I am honestly surprised it worked. like holy shit \n";
    return 1;
}
    
    void sshconnection::disconnect()
    {
        if (session != nullptr)
        {
            ssh_disconnect(session);
            ssh_free(session);
            session = nullptr;
        }
    }
