#include "GroupService.h"
#include<string>
#include<stdexcept>
using namespace std;

GroupService::GroupService(IGroupRepository* repo)
    : groupRepo(repo) {}

int GroupService::createGroup(const string& name) {
    Group g;
    g.name = name;
    return groupRepo->createGroup(g);
}
