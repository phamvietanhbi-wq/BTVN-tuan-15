#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;


struct Node {
    string title;      
    int pages;          
    vector<Node*> children; 

    Node(string t, int p) : title(t), pages(p) {}
};


int demSoChuong(Node* root) {
    if (!root) return 0;
    return root->children.size(); 
}


int tinhTongSoTrang(Node* node) {
    int total = node->pages;
    for (Node* child : node->children) {
        total += tinhTongSoTrang(child);
    }
    return total;
}

Node* timChuongDaiNhat(Node* root) {
    if (!root || root->children.empty()) return NULL;
    
    Node* longest = root->children[0];
    int maxPages = tinhTongSoTrang(longest);

    for (size_t i = 1; i < root->children.size(); i++) {
        int currentPages = tinhTongSoTrang(root->children[i]);
        if (currentPages > maxPages) {
            maxPages = currentPages;
            longest = root->children[i];
        }
    }
    return longest;
}

bool xoaMuc(Node* parent, string targetTitle) {
    for (auto it = parent->children.begin(); it != parent->children.end(); ++it) {
        if ((*it)->title == targetTitle) {
            parent->children.erase(it); 
            return true;
        }
        if (xoaMuc(*it, targetTitle)) return true;
    }
    return false;
}

void inDeMucChuong(Node* root, string chapterTitle) {
    Node* targetChapter = NULL;
    for (Node* child : root->children) {
        if (child->title == chapterTitle) {
            targetChapter = child;
            break;
        }
    }

    if (targetChapter) {
        cout << "Cac muc trong " << chapterTitle << ":" << endl;
        for (Node* sub : targetChapter->children) {
            cout << "- " << sub->title << " (" << sub->pages << " trang)" << endl;
        }
    } else {
        cout << "Khong tim thay chuong: " << chapterTitle << endl;
    }
}

int main() {
    Node* book = new Node("Giao trinh C++", 0);
    Node* c1 = new Node("Chuong 1: Co ban", 10);
    c1->children.push_back(new Node("1.1 Bien", 5));
    c1->children.push_back(new Node("1.2 Kieu du lieu", 8));
    book->children.push_back(c1);
    Node* c2 = new Node("Chuong 2: Cau truc", 15);
    c2->children.push_back(new Node("2.1 Mang", 20));
    c2->children.push_back(new Node("2.2 Con tro", 25));
    book->children.push_back(c2);
    cout << "So chuong cua sach: " << demSoChuong(book) << endl; 

    Node* maxC = timChuongDaiNhat(book); 
    if (maxC) cout << "Chuong dai nhat la: " << maxC->title << endl;

    cout << "\n In de muc Chuong 2 " << endl;
    inDeMucChuong(book, "Chuong 2: Cau truc");

    cout << "\n Xoa muc '1.1 Bien' " << endl;
    if (xoaMuc(book, "1.1 Bien")) { 
        cout << "Da xoa thanh cong. Cap nhat lai so trang..." << endl;
    }
    return 0;
}