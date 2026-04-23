//
// Created by wzj on 2021/12/3.
//

#ifndef FINAL_SRC_HPP
#define FINAL_SRC_HPP

#include <string>
#include <vector>
#include <iostream>
using namespace std;

class LinkedHashMap;
struct Node{
    Node* next=nullptr;
    Node* timePre=nullptr;
    Node* timeNext=nullptr;

    int key=0;
    string value;
};

struct Data{
    int key;
    string value;
};

vector<Data> traverseByTime(const LinkedHashMap& obj);
vector<Data> traverseByIndex(const LinkedHashMap& obj);

class LinkedHashMap{
public:
    int len;
    Node** array;
    Node* beg;
    Node* current;
    vector<Data> (*forEachMethod)(const LinkedHashMap&);

    LinkedHashMap(int _len_,bool forEachByTime){
        len=_len_;
        beg=new Node();
        current=beg;
        array=new Node*[len];
        for(int i=0;i<len;i++)
            array[i]=nullptr;
        if(forEachByTime)
            forEachMethod=traverseByTime;
        else
            forEachMethod=traverseByIndex;
    }

    ~LinkedHashMap(){
        Node* temp = beg->timeNext;
        while(temp != nullptr){
            Node* next = temp->timeNext;
            delete temp;
            temp = next;
        }
        delete beg;
        delete[] array;
    }

    void insert(int key,string value){
        Node* newNode = new Node();
        newNode->key = key;
        newNode->value = value;
        
        newNode->next = array[key];
        array[key] = newNode;
        
        newNode->timePre = current;
        newNode->timeNext = nullptr;
        current->timeNext = newNode;
        current = newNode;
    }

    void remove(int key,string value){
        Node* prev = nullptr;
        Node* curr = array[key];
        
        while(curr != nullptr){
            if(curr->value == value){
                if(prev == nullptr){
                    array[key] = curr->next;
                } else {
                    prev->next = curr->next;
                }
                
                if(curr->timePre != nullptr){
                    curr->timePre->timeNext = curr->timeNext;
                }
                if(curr->timeNext != nullptr){
                    curr->timeNext->timePre = curr->timePre;
                }
                
                if(curr == current){
                    current = curr->timePre;
                }
                
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
    }

    vector<string> ask(int key)const{
        vector<string> result;
        Node* curr = array[key];
        while(curr != nullptr){
            result.push_back(curr->value);
            curr = curr->next;
        }
        return result;
    }

    vector<Data> forEach()const{
        return forEachMethod(*this);
    }
};

vector<Data> traverseByTime(const LinkedHashMap& obj){
    vector<Data> result;
    Node* curr = obj.beg->timeNext;
    while(curr != nullptr){
        Data d;
        d.key = curr->key;
        d.value = curr->value;
        result.push_back(d);
        curr = curr->timeNext;
    }
    return result;
}

vector<Data> traverseByIndex(const LinkedHashMap& obj){
    vector<Data> result;
    for(int i = 0; i < obj.len; i++){
        Node* curr = obj.array[i];
        while(curr != nullptr){
            Data d;
            d.key = curr->key;
            d.value = curr->value;
            result.push_back(d);
            curr = curr->next;
        }
    }
    return result;
}

#endif //FINAL_SRC_HPP

// Main program
int main() {
    int len;
    int traverseMethod;
    cin >> len >> traverseMethod;
    
    LinkedHashMap map(len, traverseMethod == 1);
    
    int n;
    cin >> n;
    
    for(int i = 0; i < n; i++){
        string command;
        cin >> command;
        
        if(command == "insert"){
            int key;
            string value;
            cin >> key >> value;
            map.insert(key, value);
        }
        else if(command == "remove"){
            int key;
            string value;
            cin >> key >> value;
            map.remove(key, value);
        }
        else if(command == "ask"){
            int key;
            cin >> key;
            vector<string> result = map.ask(key);
            cout << result.size();
            for(size_t j = 0; j < result.size(); j++){
                cout << " " << result[j];
            }
            cout << endl;
        }
        else if(command == "forEach"){
            vector<Data> result = map.forEach();
            cout << result.size();
            for(size_t j = 0; j < result.size(); j++){
                cout << " " << result[j].key << " " << result[j].value;
            }
            cout << endl;
        }
    }
    
    return 0;
}
