#pragma once
#include "../repository/interfaces/IUserRepository.h"
#include "../domain/User.h"
#include<string>
using namespace std;

class UserService{
    private:
        IUserRepository* userRepo;
    public:
        explicit UserService(IUserRepository* repo);
        int createUser(const string& name, const string& email);
        User getUser(int userId);
};