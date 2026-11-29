#ifndef USER_H
#define USER_H

#include <string>

using namespace std;

class User
{
protected:
    int id;
    string name;
    string username;
    string password;
    bool isActive;

public:
    User(int id, string name, string username, string password);

    int getId() const;
    string getName() const;
    string getUsername() const;
    string getPassword() const;

    bool checkPassword(const string &password) const;

    bool getIsActive() const;
    void setActiveStatus(bool status);
    void deactivate();
    void activate();

    virtual string role() const = 0;

    virtual ~User();
};

#endif