#include <iostream>
#include <vector>
#include <queue>
#include <chrono> 

using namespace std;
using namespace std::chrono;

struct Node {
    int value;
    Node *l, *r;
    Node(int x) : value(x), l(NULL), r(NULL) {}
};

Node* chenphantu(const vector<int>& a) {
    int n = a.size();
    if (n == 0) return NULL;
    Node* root = new Node(a[0]);
    queue<Node*> q;
    q.push(root);
    int i = 1;
    while (i < n) {
        Node* c = q.front();
        q.pop();
        if (i < n) {
            c->l = new Node(a[i++]);
            q.push(c->l);
        }
        if (i < n) {
            c->r = new Node(a[i++]);
            q.push(c->r);
        }
    }
    return root;
}

bool caygiongnhau(Node* t1, Node* t2) {
    if (t1 == NULL && t2 == NULL) return true;
    if (t1 == NULL || t2 == NULL || t1->value != t2->value) return false;
    return  caygiongnhau(t1->l, t2->l) &&  caygiongnhau(t1->r, t2->r);
}

int main() {
    vector<int> data1 = {1, 2, 3, 4, 5};
    vector<int> data2 = {1, 2, 3, 4, 5};
    Node* root1 = chenphantu(data1);
    Node* root2 = chenphantu(data2);
    if (caygiongnhau(root1, root2))
        cout << "Hai cay giong het nhau.\n";
    else
        cout << "Hai cay khac nhau.\n";

    int N = 100005;
    vector<int> largeData(N, 10);
    Node* largeRoot1 = chenphantu(largeData);
    Node* largeRoot2 = chenphantu(largeData);
    auto start = high_resolution_clock::now();
    bool result = caygiongnhau(largeRoot1, largeRoot2);
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);
    cout << "\nKiem tra voi N = " << N << "\n";
    cout << "Ket qua: " << (result ? "Giong nhau" : "Khac nhau") << "\n";
    cout << "Thoi gian thuc thi: " << duration.count() << "\n";
    return 0;
}