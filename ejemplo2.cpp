#include<iostream>
#include<unistd.h>
using namespace std;
int main(){
    cout<<"Demostracion de fork()"<<endl;
    fork();
    fork();
    cout<<"hola linux"<<endl;
    return 0;
}