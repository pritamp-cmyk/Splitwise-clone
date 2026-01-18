#pragma once
#include <string>
#include "../../domain/User.h"
#include <optional>
using namespace std;

class IUserRepository{
    public:
        virtual int createUser(const User& user) = 0;
        virtual bool existsByEmail(const string& email)=0;
        virtual bool existsById(int userId)=0;
        virtual optional<User> findById(int userId)=0;
        virtual ~IUserRepository() = default;
};