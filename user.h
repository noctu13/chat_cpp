#pragma once
#include <string>
 
class User
{
public:
    void UserRegistration(std::string login, std::string password) {
        this->login = login;
        this->password = password;
    }
 
private:
    std::string login;
    std::string password;
};