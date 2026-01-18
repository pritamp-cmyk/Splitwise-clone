#pragma once
#include "../interfaces/IUserRepository.h"
#include <optional>
#include "../../domain/User.h"
using namespace std;
class UserRepository : public IUserRepository {
public:
    int createUser(const User& user) override;
    bool existsByEmail(const std::string& email) override;
    bool existsById(int userId) override;
    std::optional<User> findById(int userId) override;
    
};
