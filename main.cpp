#include <iostream>
#include <string>
#include "LinkedHashMap.hpp"

using namespace std;

int main() {
    int len;
    int traverseMethod;
    cin >> len >> traverseMethod;
    
    // traverseMethod: 1 = by time, 0 = by index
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
