#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <cmath>
#include <sstream>
using namespace std;

vector<vector<string>> create_vector_from_txt_file(const string &file_name);
void transform_IP_in_binnacle(vector<vector<string>> &v);
string row_to_line(const vector<string> &row);
double convert_ip_string_same_as_transform(const string &ip);

//Structs
struct NodeData {
    double ip_num;
    string raw_line;
};

template <typename T>
struct Node {
    T data;
    Node *left;
    Node* right;
    Node(T val) : data(val), left(nullptr), right(nullptr) {}
};

//Key Handler
template<typename T>
double get_key(const T &v) {
    return static_cast<double>(v);
}

double get_key(const NodeData &v) {
    return v.ip_num;
}

//BST Functions
template<typename T>
Node<T>* insert_val(Node<T>* root, T val) {
    if (!root) {
        return new Node<T>(val);
    }
    if (get_key(val) < get_key(root->data)) {
        root->left = insert_val(root->left, val);
    } else {
        root->right = insert_val(root->right, val);
    }
    return root;
}

Node<NodeData>* bst_search(Node<NodeData>* root, double key) {
    if (!root) {
        return nullptr;
    }
    if (key == get_key(root->data)) {
        return root;
    }
    if (key < get_key(root->data)){
        return bst_search(root->left, key);
    }
    return bst_search(root->right, key);
}

void print_tree(Node<NodeData>* root, int depth = 0) {
    if (!root) {
        return;
    }

    print_tree(root->right, depth+1);

    for (int i = 0; i< depth * 4; i++) {
        cout<<" ";
    }
    cout<<static_cast<long long>(root->data.ip_num)<<endl;

    print_tree(root->left, depth + 1);
}


int main() {
    Node<NodeData>* root = nullptr;
    string file_name;
    vector<vector<string>> binnacle;

    //valid file name
    while (true) {
        cout << "Enter the file name: ";
        cin >> file_name;

        binnacle = create_vector_from_txt_file(file_name);
        if (binnacle.empty()) {
            cout << "File not found, try again." << endl;
        } else {
            break;
        }
    }


    transform_IP_in_binnacle(binnacle);
    //Insert values (BST)
    for (auto &line : binnacle) {
        double ipnum = stod(line[3]);
        string full = row_to_line(line);
        NodeData nd{ipnum, full};
        root = insert_val(root, nd);
    }

    //Menu
    int opt;
    while (opt != 3) {
        cout<<"\nMENU"<<endl;
        cout<<"1) Show Tree"<<endl;
        cout<<"2) Search by IP"<<endl;
        cout<<"3) Exit"<<endl;
        cout<<"Choose option: "; cin>>opt;

        if (opt == 1) {
            print_tree(root);
        } else if (opt == 2) {
            string ipq;
            cout << "IP to search (enter A.B.C.D:port): ";
            cin >> ipq;
            double key = convert_ip_string_same_as_transform(ipq);
            Node<NodeData>* found = bst_search(root, key);
            if (found) cout<< "Found:"<<endl<<found->data.raw_line <<endl;
            else cout<<"Not found"<<endl;
        }
    }

    return 0;
}


//Function to store the txt file in a vector of 'string' vectors
vector<vector<string>> create_vector_from_txt_file(const string &file_name){
    //Empty vector
    vector<vector<string>>  v;
    ifstream file(file_name);
    string line;

    if (!file.is_open()) {
        cerr << "File couldn't be opened." << endl;
        return v;
    }

    while (getline(file, line)) {
        // saltar líneas vacías
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        vector<string> row;
        while (ss >> token) {
            row.push_back(token);
        }
        // Guardamos además la línea completa como último elemento opcional
        // row.push_back(line); // no necesario, porque reconstruimos full_line luego
        v.push_back(row);
    }

    file.close();
    return v;
}

string row_to_line(const vector<string> &row) {
    string s;
    for (size_t i = 0; i < row.size(); i++) {
        s += row[i];
        if (i < row.size() - 1) {
            s += " ";
        }
    }
    return s;
}


void transform_IP_in_binnacle(vector<vector<string>> &v) {
    // ###.##.###.### (IP) :#### (Port)
    string A;
    string B;
    string C;
    string D;
    string port;
    int a = 0;
    int b = 0;
    int c = 0;
    int d = 0;
    int current_index = 0;
    for (auto &e : v) {
        current_index = 0;
        for (auto character : e[3]) {
            if (isdigit(character)) {
                if (current_index == 0) {
                    A += character;
                } else if (current_index == 1) {
                    B += character;
                } else if (current_index == 2) {
                    C += character;
                } else if (current_index == 3){
                    D += character;
                } else if (current_index == 4) {
                    port += character;
                } else {
                    cout << "Something went wrong :(\n";
                    return;
                }

            } else {
                if (current_index == 0) {
                    a = stoi(A);
                    current_index ++;
                } else if (current_index == 1) {
                    b = stoi(B);
                    current_index ++;
                } else if (current_index == 2) {
                    c = stoi(C);
                    current_index ++;
                } else if (current_index == 3) {
                    d = stoi(D);
                    current_index ++;
                }

            }
        }
        double numeric_IP = (a * pow(256, 3)) + (b * pow(256, 2)) + (c * 256) + d;
        e[3] = to_string((long long)numeric_IP);
        A.clear();
        B.clear();
        C.clear();
        D.clear();
        port.clear();
    }
}

double convert_ip_string_same_as_transform(const string &ip) {
    stringstream ss(ip);
    string A,B,C,D;
    getline(ss,A,'.');
    getline(ss, B, '.');
    getline(ss, C, '.');
    getline(ss, D, ':');

    return (stod(A) * pow(256, 3)) + (stod(B) * pow(256, 2)) + (stod(C) * 256) + stod(D);

}

