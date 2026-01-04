#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
struct Node {
    int value;
    Node *l, *r;
    Node(int x) : value(x), l(NULL), r(NULL) {}
};

Node* chenphantu(int a[], int n) {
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

void preorder(Node* root) {
    if (root) {
        cout << root->value << " ";
        preorder(root->l);
        preorder(root->r);
    }
}

void inorder(Node* root) {
    if (root) {
        inorder(root->l);
        cout << root->value << " ";
        inorder(root->r);
    }
}

void postorder(Node* root) {
    if (root) {
        postorder(root->l);
        postorder(root->r);
        cout << root->value << " ";
    }
}

void vundong(Node* root, vector<int>& a) {
    if (!root) return;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* c = q.front();
        q.pop();
        a.push_back(c->value);
        if (c->l) q.push(c->l);
        if (c->r) q.push(c->r);
    }
}

void heapify(vector<int>& a, int n, int i) {
    int m = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    if (l < n && a[l] > a[m]) m = l;
    if (r < n && a[r] > a[m]) m = r;
    if (m != i) {
        swap(a[i], a[m]);
        heapify(a, n, m);
    }
}

void buildHeap(vector<int>& a) {
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(a, n, i);
    }
}

int main() {
    int data[] = {4, 16, 14, 2, 8, 1, 3, 10, 9, 1, 2, 3, 4, 5, 6, 7, 8, 9, 7, 10};
    int n = sizeof(data) / sizeof(data[0]);
    Node* root = chenphantu(data, n);
    cout << "Duyet truoc: "; preorder(root); cout << "\n";
    cout << "Duyet giua:  "; inorder(root);  cout << "\n";
    cout << "Duyet sau:   "; postorder(root); cout << "\n";
    vector<int> heapData;
    vundong(root, heapData);
    buildHeap(heapData);
    Node* heapRoot = chenphantu(heapData.data(), heapData.size());
    cout << "Duyet truoc: "; preorder(heapRoot); cout << endl;
    return 0;
}