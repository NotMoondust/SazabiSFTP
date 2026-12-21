#ifndef SSH_CONNECTION_HPP
#define SSH_CONNECTION_HPP
#include <libssh/libssh.h>
#include <string>


class sshconnection
{
public:
   sshconnection();
    ~sshconnection();

    bool connect();
    void disconnect();
    void setPrivateKey(const std::string& path);
    void setPassphrase(const std::string& password);
private:
    ssh_session session = nullptr;
    std::string privateKeyPath;
    std::string passphrase;
    std::string hostname;
    std::string username;
   
    int port = 22;
};
#endif
