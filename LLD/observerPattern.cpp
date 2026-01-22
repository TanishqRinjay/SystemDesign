#include<bits/stdc++.h>
using namespace std;

class ISubscriber{
    public:
    virtual void notify(string msg) = 0;
};

class User : public ISubscriber{
    private:
        int userId;
    public:
        User(int userId){
            this->userId = userId;
        }    
        void notify(string msg){
            cout<<"User "<<userId<<" received message: "<<msg<<endl;
        }
};

class Group {
    private:
        list<ISubscriber*> Users;
    public:
        void subscribe(ISubscriber* user){
            Users.push_back(user);
        }
        void unsubscribe(ISubscriber* user){
            Users.remove(user);
        }
        void notify(string msg){
            for(ISubscriber* user : Users){
                user->notify(msg);
            }
        }
};

int main(){
    Group * group = new Group();
    User * user1 = new User(1);
    User * user2 = new User(2);
    User * user3 = new User(3);
    group->subscribe(user1);
    group->subscribe(user2);
    group->subscribe(user3);
    group->notify("Hello, this is a message from the group");
    group->unsubscribe(user3);
    group->notify("Hello, this is a message from the group after unsubscribing user 3");
    return 0;
}