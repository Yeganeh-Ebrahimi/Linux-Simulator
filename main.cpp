#include <iostream>
#include <sstream>
#include <string>

using namespace std;

// 1.Structure for File/Directory Node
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

void addChild(DirectoryNode* parent, DirectoryNode* childNode) {
    if (!parent->child) {
        parent->child = childNode;
    } else {
        DirectoryNode* temp = parent->child;
        while (temp->sibling) {
            temp = temp->sibling;
        }
        temp->sibling = childNode;
    }
}

DirectoryNode* findChild(DirectoryNode* parent, const string& name) {
    if (!parent) return nullptr;
    DirectoryNode* temp = parent->child;
    while (temp) {
        if (temp->name == name)
            return temp;
        temp = temp->sibling;
    }
    return nullptr;
}

// 2.Path Management (Stack using Linked List)
struct PathNode {
    DirectoryNode* dir;
    PathNode* next;

    PathNode(DirectoryNode* d) {
        dir = d;
        next = nullptr;
    }
};

class PathList {
private:
    PathNode* head;
    PathNode* tail;

public:
    PathList() {
        head = tail = nullptr;
    }

    void clear() {
        while (head) {
            PathNode* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
    }

    void push(DirectoryNode* dir) {
        PathNode* newNode = new PathNode(dir);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void removeLast() {
        if (!head) return;
        if (head == tail && head->dir->name == "root") return; 
        
        if (head == tail) {
            delete head;
            head = tail = nullptr;
            return;
        }
        PathNode* temp = head;
        while (temp->next != tail) {
            temp = temp->next;
        }
        delete tail;
        tail = temp;
        tail->next = nullptr;
    }

    DirectoryNode* Last() {
        return tail ? tail->dir : nullptr;
    }

    void print() {
        if (!head) {
            cout << "/" << endl;
            return;
        }
        PathNode* temp = head;
        if (temp && temp->dir->name == "root") {
            cout << ""; 
        }
        while (temp) {
            if (temp->dir->name == "root") {
                cout << "/";
            } else {
                cout << temp->dir->name << (temp->next ? "/" : "");
            }
            temp = temp->next;
        }
        cout << endl;
    }
};

// 3.Command History Queue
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
        if (cmd.empty()) return;
        HistoryNode* newNode = new HistoryNode(cmd);
        if (!rear) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    void show() {
        HistoryNode* temp = front;
        int count = 1;
        while (temp) {
            cout << "  " << count++ << "  " << temp->command << endl;
            temp = temp->next;
        }
    }
};

// 4.Core File System Operations
void cd(string path, PathList& pathList, DirectoryNode* root) {
    if (path.empty() || path == "~") {
        pathList.clear();
        pathList.push(root);
        DirectoryNode* home = findChild(root, "home");
        if (home) pathList.push(home);
        return;
    }

    if (path == "..") {
        pathList.removeLast();
        return;
    }

    if (path == ".") return;

    bool isAbsolute = (path[0] == '/');
    stringstream ss(path);
    string token;
    
    PathList tempPath;
    if (isAbsolute) {
        tempPath.push(root);
    } else {
        pathList.clear(); 
        tempPath.push(root); 
    }

    DirectoryNode* current = isAbsolute ? root : pathList.Last();
    
    while (getline(ss, token, '/')) {
        if (token.empty() || token == ".") continue;
        if (token == "..") {
            pathList.removeLast();
            current = pathList.Last();
            continue;
        }

        DirectoryNode* nextNode = findChild(current, token);
        if (nextNode) {
            if (nextNode->isFile) {
                cout << "cd: not a directory: " << token << endl;
                return;
            }
            pathList.push(nextNode);
            current = nextNode;
        } else {
            cout << "cd: no such file or directory: " << token << endl;
            return;
        }
    }
}

void ls(DirectoryNode* current) {
    DirectoryNode* child = current->child;
    if (!child) {
        return; 
    }
    while (child) {
        if (child->isFile) {
            cout << child->name << "  "; 
        } else {
            cout << child->name << "/  "; 
        }
        child = child->sibling;
    }
    cout << endl;
}

void mkdir(const string& name, DirectoryNode* current) {
    if (findChild(current, name)) {
        cout << "mkdir: cannot create directory '" << name << "': File exists" << endl;
        return;
    }
    DirectoryNode* newDir = new DirectoryNode(name, false);
    addChild(current, newDir);
}

void touch(const string& name, DirectoryNode* current) {
    if (findChild(current, name)) {
        return; 
    }
    DirectoryNode* newFile = new DirectoryNode(name, true);
    addChild(current, newFile); 
}

void rm(const string& name, DirectoryNode* current) {
    DirectoryNode* prev = nullptr;
    DirectoryNode* temp = current->child;

    while (temp) {
        if (temp->name == name) {
            if (!temp->isFile && temp->child) {
                cout << "rm: cannot remove '" << name << "': Is a directory and not empty" << endl;
                return;
            }

            if (prev) {
                prev->sibling = temp->sibling;
            } else {
                current->child = temp->sibling;
            }
            delete temp;
            return;
        }
        prev = temp;
        temp = temp->sibling;
    }
    cout << "rm: cannot remove '" << name << "': No such file or directory" << endl;
}

// 5.Initial File System Builder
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

    DirectoryNode* file1 = new DirectoryNode("file1.txt", true);
    DirectoryNode* file2 = new DirectoryNode("file2.txt", true);
    DirectoryNode* documents = new DirectoryNode("Documents");
    addChild(user, file1);
    addChild(user, file2);
    addChild(user, documents);

    DirectoryNode* downloads = new DirectoryNode("Downloads");
    addChild(guest, downloads);

    return root;
}

// 6.Main Interactive Shell Loop
int main() {
    DirectoryNode* root = buildFileSystem();
    PathList pathList;
    History history;
    pathList.push(root);

    string input;
    while (true) {
        cout << "[linux-shell ";
        pathList.print();
        cout << "]$ ";
        
        getline(cin, input);
        if (input.empty()) continue;
        
        history.enqueue(input);

        if (input == "exit") break;

        stringstream ss(input);
        string command, arg;
        ss >> command;
        ss >> arg;

        if (command == "cd") {
            cd(arg, pathList, root);
        }
        else if (command == "pwd") {
            pathList.print();
        }
        else if (command == "touch") {
            if (!arg.empty())
                touch(arg, pathList.Last());
            else
                cout << "touch: missing file operand" << endl;
        }
        else if (command == "mkdir") {
            if (!arg.empty())
                mkdir(arg, pathList.Last());
            else
                cout << "mkdir: missing operand" << endl;
        }
        else if (command == "rm") {
            if (!arg.empty())
                rm(arg, pathList.Last());
            else
                cout << "rm: missing operand" << endl;
        }
        else if (command == "ls") {
            ls(pathList.Last());
        }
        else if (command == "history") {
            history.show();
        }
        else {
            cout << command << ": command not found" << endl;
        }
    }

    return 0;
}