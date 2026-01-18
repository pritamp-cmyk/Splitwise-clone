#include "UserService.h"
#include <stdexcept>
using namespace std;

UserService::UserService(IUserRepository* repo): userRepo(repo){}

int UserService::createUser(const string& name, const string& email){
    if(userRepo->existsByEmail(email)){
        throw runtime_error("Email already exists");
    }
    User user;
    user.name = name;
    user.email =email;
    return userRepo->createUser(user);
}

User UserService::getUser(int userId){
    auto userOpt = userRepo->findById(userId);
    if(!userOpt.has_value()){
        throw runtime_error("User not found");
    }
    return userOpt.value();
}