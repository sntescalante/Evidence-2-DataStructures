#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <cmath>
#include <format>
using namespace std;

vector<vector<string>> create_vector_from_txt_file(string file_name);
void transform_IP_in_binnacle(vector<vector<string>> &v);


template <typename T>
struct Node {
    T data;
    Node *left;
    Node* right;

    Node(T val) : data(val), left(nullptr), right(nullptr) {}
};

template <typename T>
Node<T>* insert_val(Node<T>* root, T val) {
    if (!root) {
        return new Node<T>(val);
    }
    if (val < root->data) {
        root->left = insert_val(root->left, val);
    } else {
        root->right = insert_val(root->right, val);
    }

    return root;
}

int main() {
    vector<vector<string>> binnacle = create_vector_from_txt_file("binnacle.txt");
    Node<double>* root = nullptr;
    for (auto line : binnacle) {
        root = insert_val(root, stod(line[3]));
    }
    return 0;
}


//Function to store the txt file in a vector of 'string' vectors
vector<vector<string>> create_vector_from_txt_file(string file_name) {
    //Empty vector
    vector<vector<string>>  v;
    vector<string> row;
    char c;
    string line;
    ifstream file(file_name);
    //If file was not found
    if (!file.is_open()) {
        cerr << "File couldn't be opened." << endl;
        return v;
    }
    while (file.get(c)) {
        if (c == ' ') {
            row.push_back(line);
            line.clear();
        } else if (c == '\n') {
            row.push_back(line);
            v.push_back(row);
            line.clear();
            row.clear();
        } else {
            line += c;
        }
    }

    if (!line.empty()) {
        row.push_back(line);
        line.clear();
    }
    if (!row.empty()) {
        v.push_back(row);
        row.clear();
    }

    file.close();

    transform_IP_in_binnacle(v);

    for (int i = 0; i < 5; i++) {
        for (auto e : v[i]) {
            cout << e << " ";
        }
        cout << "\n";
    }
    return v;
}

void transform_IP_in_binnacle(vector<vector<string>> &v) {
    double numeric_IP; // ###.##.###.### (IP) :#### (Port)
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
        numeric_IP = (a * pow(256,3)) + (b * pow(256,1)) + (c * 256) + d;
        e[3] = format("{:.0f}", numeric_IP);
        A.clear();
        B.clear();
        C.clear();
        D.clear();
        port.clear();
    }
}