
#include <iostream>
#include <string>
#include <vector>
using namespace std;
struct Node {
    int index;          
    string name;        
    Node *l, *r;        

    Node(int idx, string n) : index(idx), name(n), l(NULL), r(NULL) {}
};


bool isCopy(Node* root1, Node* root2) {
    if (root1 == NULL && root2 == NULL) return true;
    if (root1 == NULL || root2 == NULL) return false;
    if (root1->index != root2->index || root1->name != root2->name) {
        return false;
    }
    return isCopy(root1->l, root2->l) && isCopy(root1->r, root2->r);
}

int main() {
    Node* book1 = new Node(1, "Chuong 1");
    book1->l = new Node(11, "Muc 1.1");
    book1->r = new Node(12, "Muc 1.2");
    Node* book2 = new Node(1, "Chuong 1");
    book2->l = new Node(11, "Muc 1.1");
    book2->r = new Node(12, "Muc 1.2");
    if (isCopy(book1, book2)) {
        cout << "Hai cuon sach la ban copy cua nhau" << endl;
    } else {
        cout << "Hai cuon sach khong giong nhau" << endl;
    }
    return 0;
}

