#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;


struct DirectoryNode {
    string name;
    DirectoryNode* child;
    DirectoryNode* sibling;
    bool isFile;
    DirectoryNode(string n, bool file = false) {
        name = n;
        child = nullptr;
        sibling = nullptr;
        isFile = file;
    }
};
void addChild(DirectoryNode* parent, DirectoryNode* child) {
    if (!parent->child) {
        parent->child = child;
    }
    else {
        DirectoryNode* temp = parent->child;
        while (temp->sibling) {
            temp = temp->sibling;
        }
        temp->sibling = child;
    }
}
DirectoryNode* findChild(DirectoryNode* parent, const string& name) {
    DirectoryNode* temp = parent->child;
    while (temp) {
        if (temp->name == name)
            return temp;
        temp = temp->sibling;
    }
    return nullptr;
}


struct Node {
    DirectoryNode* dir;
    Node* next;

    Node(DirectoryNode* d) {
        dir = d;
        next = nullptr;
    }
};
class Stack {
private:
    Node* top;

public:
    Stack() {
        top = nullptr;
    }

    void push(DirectoryNode* dir) {
        Node* newNode = new Node(dir);
        newNode->next = top;
        top = newNode;
    }

    void pop() {
        if (!top) return;
        Node* temp = top;
        top = top->next;
        delete temp;
    }

    DirectoryNode* peek() {
        return top ? top->dir : nullptr;
    }

    bool isEmpty() {
        return top == nullptr;
    }

    void clear() {
        while (top) pop();
    }

    vector<string> PathVector() const {
        vector<string> revers;
        Node* current = top;
        while (current) {
            revers.push_back(current->dir->name);
            current = current->next;
        }
        reverse(revers.begin(), revers.end());
        return revers;
    }
};


struct HistoryNode {
    string command;
    HistoryNode* next;
    HistoryNode(string cmd) : command(cmd), next(nullptr) {}
};
class History {
    HistoryNode* front;
    HistoryNode* rear;
public:
    History() : front(nullptr), rear(nullptr) {}

    void enqueue(const string& cmd) {
        HistoryNode* newNode = new HistoryNode(cmd);
        if (!rear) {
            front = rear = newNode;
        }
        else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    void show() {
        HistoryNode* temp = front;
        int count = 1;
        while (temp) {
            cout << count++ << ": " << temp->command << endl;
            temp = temp->next;
        }
    }
};


void cd(string path, Stack& List, DirectoryNode* root) {
    if (path == "..") {
        if (!List.isEmpty()) {
            List.pop();
        }
        return;
    }

    if (path[0] == '/') {
        Stack temp;
        temp.push(root);
        stringstream ss(path);
        string token;
        DirectoryNode* current = root;

        while (getline(ss, token, '/')) {
            if (token.empty()) continue;
            current = findChild(current, token);
            if (current) {
                temp.push(current);
            } else {
                cout << "not found: " << token << endl;
                return;
            }
        }

        List = temp;
    } else {
        DirectoryNode* current = List.peek();
        DirectoryNode* child = findChild(current, path);
        if (child) {
            List.push(child);
        }
    }
}
void ls(DirectoryNode* current) {
    DirectoryNode* child = current->child;
    if (!child) {
        cout << "(empty)\n";
        return;
    }
    while (child) {
        cout << child->name << "\t";
        child = child->sibling;
    }
    cout << endl;
}
void mkdir(const string& name, DirectoryNode* current) {
    if (findChild(current, name)) {
        cout << "directory already exists: " << name << endl;
        return;
    }
    DirectoryNode* newDir = new DirectoryNode(name);
    addChild(current, newDir);
    cout << "Directory created: " << name << endl;
}
void rm(const string& name, DirectoryNode* current) {
    DirectoryNode* prev = nullptr;
    DirectoryNode* temp = current->child;

    while (temp) {
        if (temp->name == name) {
            if (temp->child) {
                cout << "directory not empty: " << name << endl;
                return;
            }

            if (prev) {
                prev->sibling = temp->sibling;
            }
            else {
                current->child = temp->sibling;
            }
            delete temp;
            cout << "Deleted: " << name << endl;
            return;
        }

        prev = temp;
        temp = temp->sibling;
    }

    cout << "no such file or directory: " << name << endl;
}
void touch(const string& name, DirectoryNode* current) {
    if (name.empty()) {
        cout << "missing file name\n";
        return;
    }

    DirectoryNode* existing = current->child;
    while (existing) {
        if (existing->name == name) {
            cout << "cannot create file '" << name << "': File exists\n";
            return;
        }
        existing = existing->sibling;
    }

    DirectoryNode* newFile = new DirectoryNode(name, true);
    newFile->sibling = current->child;
    current->child = newFile;

    cout << "File '" << name << "' created.\n";
}
void pwd(Stack& pathStack) {
    if (pathStack.isEmpty()) {
        cout << "/" << endl;
        return;
    }

    vector<string> path = pathStack.PathVector();

    cout << "/";
    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i];
        if (i != path.size() - 1) cout << "/";
    }
    cout << endl;
}


DirectoryNode* buildFileSystem() {
    DirectoryNode* root = new DirectoryNode("root");

    DirectoryNode* home = new DirectoryNode("home");
    DirectoryNode* etc = new DirectoryNode("etc");
    DirectoryNode* bin = new DirectoryNode("bin");
    DirectoryNode* var = new DirectoryNode("var");
    DirectoryNode* tmp = new DirectoryNode("tmp");

    addChild(root, home);
    addChild(root, etc);
    addChild(root, bin);
    addChild(root, var);
    addChild(root, tmp);

    DirectoryNode* user = new DirectoryNode("user");
    DirectoryNode* guest = new DirectoryNode("guest");
    addChild(home, user);
    addChild(home, guest);

    DirectoryNode* file1 = new DirectoryNode("file1.txt");
    DirectoryNode* file2 = new DirectoryNode("file2.txt");
    DirectoryNode* documents = new DirectoryNode("Documents");
    addChild(user, file1);
    addChild(user, file2);
    addChild(user, documents);

    DirectoryNode* downloads = new DirectoryNode("Downloads");
    addChild(guest, downloads);

    return root;
}
bool isValidCommand(const string& cmd) {
    string validCommands[] = { "cd", "ls", "pwd","touch", "mkdir", "rm", "history" };
    for (const string& valid : validCommands) {
        if (cmd == valid) return true;
    }
    return false;
}


void deleteDirectoryTree(DirectoryNode* node) {
    if (!node) return;
    deleteDirectoryTree(node->child);
    deleteDirectoryTree(node->sibling);
    delete node;
}
void saveDirectory(DirectoryNode* node, ofstream& file, int depth = 0) {
    if (!node) return;
    for (int i = 0; i < depth; ++i) {
        file << "  ";
    }
    file << node->name << endl;
    DirectoryNode* child = node->child;
    while (child) {
        saveDirectory(child, file, depth + 1);
        child = child->sibling;
    }
}
void save(const string& filename, DirectoryNode* root) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "cannot open file: " << filename << endl;
        return;
    }
    saveDirectory(root, file);
    file.close();
    cout << "File system saved to " << filename << endl;
}


DirectoryNode* load(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "load: cannot open file: " << filename << endl;
        return nullptr;
    }

    Stack stack;
    DirectoryNode* root = nullptr;
    string line;

    while (getline(file, line)) {
        int depth = 0;
        while (depth * 2 < line.size() && line[depth * 2] == ' ') {
            ++depth;
        }

        string name = line.substr(depth * 2);
        if (name.empty()) continue;

        bool isFile = false;
        if (name.find('.') != string::npos) {
            isFile = true;
        }

        DirectoryNode* newNode = new DirectoryNode(name, isFile);

        if (depth == 0) {
            root = newNode;
            stack = Stack();
            stack.push(root);
        } else {
            if (!stack.isEmpty()) {
                DirectoryNode* parent = stack.peek();
                if (!parent->child) {
                    parent->child = newNode;
                } else {
                    DirectoryNode* temp = parent->child;
                    while (temp->sibling) temp = temp->sibling;
                    temp->sibling = newNode;
                }
            }
            stack.push(newNode);
        }
    }

    file.close();
    if (!root) {
        cout << "empty file or invalid format" << endl;
        return nullptr;
    }

    cout << "File system loaded from " << filename << endl;
    return root;
}


int main() {
    DirectoryNode* root = buildFileSystem();
    Stack List;
    History history;

    List.push(root);

    string input;
    while (true) {
        cout << "$";
        getline(cin, input);
        history.enqueue(input);

        if (input == "exit") break;

        stringstream ss(input);
        string command, arg;
        ss >> command;
        ss >> arg;

        if (command == "cd")
        {
            if (arg[0]=='/') {
                List.clear();
                List.push(root);
                List.push(findChild(root, "home"));

            }
            cd(arg, List, root);
        }
        else if (command == "pwd")
          {  ;
            pwd(List);}
        else if (command == "touch") {
            DirectoryNode* current = List.peek();
            if (!arg.empty())
                touch(arg, current);
            else
                cout << "Erore\n";
        }
        else if (command=="mkdir") {
            DirectoryNode* current = List.peek();
            if (!arg.empty())
                mkdir(arg, current);
            else
                cout << "Erore\n";
        }
        else if (command == "rm") {
            DirectoryNode* current = List.peek();
            if (!arg.empty())
                rm(arg, current);
            else
                cout << "Erore\n";
        }
        else if (command == "ls") {
            DirectoryNode* current = List.peek();
            ls(current);
        }
        else if (command == "save") {
            if (!arg.empty()){
                save(arg, root);}
        }
        else if (command == "load") {
            if (!arg.empty()) {
                DirectoryNode* newRoot = load(arg);
                if (newRoot) {
                    deleteDirectoryTree(root);
                    root = newRoot;
                    List.clear();
                    List.push(root);
                }
            }
        }
        else if (command == "history") {
            history.show();
        }
        else {
            cout << "Invalid command.\n";
        }
    }
    deleteDirectoryTree(root);
    return 0;
}
