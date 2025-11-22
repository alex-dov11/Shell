#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

const string HISTORY_FILE = ".kubsh_history";

int main() {
    vector<string> history;
    string input;
    
    // Загрузка истории
    ifstream in(HISTORY_FILE);
    while (getline(in, input)) history.push_back(input);
    in.close();
    
    while (cout << "> " && getline(cin, input)) {
        if (input == "\\q") break;
        
        if (input.find("echo ") == 0) {
            string content = input.substr(5);
            if (!content.empty() && content.front() == '"' && content.back() == '"')
                content = content.substr(1, content.size()-2);
            cout << content << endl;
        } else {
            cout << input << endl;
        }
        
        history.push_back(input);
    }
    
    // Сохранение истории
    ofstream out(HISTORY_FILE);
    for (auto& cmd : history) out << cmd << endl;
    
    return 0;
}