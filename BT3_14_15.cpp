#include <iostream>
using namespace std;

struct Node
{
	int value;      
	Node* left;     
	Node* right;    

	Node(int v, Node* l = NULL, Node* r = NULL)
	{
		value = v;
		left = l;
		right = r;
	}
};

class BSTree
{
private:
	Node* root;

public:
	BSTree()
	{
		root = NULL;
	}

    //Destrcutor
    ~BSTree()
	{
		makeEmpty(root);
	}

	// Kiem tra cay co rong hay khong
	bool isEmpty()
	{
		return root == NULL;
	}

	// Xoa het cac nut tren cay
	void makeEmpty()
	{
		makeEmpty(root);
	}

	// Chen mot nut moi
	void insert(int val1)
	{
		insert(val1, root);
	}

	// Tim nut theo gia tri
	Node* search(int val2)
	{
		return search(val2, root);
	}


	// Xoa rong cay
	void makeEmpty(Node*& t)
	{
		if (t == NULL)
			return;

		makeEmpty(t->left);
		makeEmpty(t->right);

		delete t;
		t = NULL;
	}

	// Chen mot nut vao cay
	void insert(int val1, Node*& t)
	{
		if (t == NULL)
		{
			t = new Node(val1);
		}
		else if (val1 < t->value)
		{
			insert(val1, t->left);
		}
		else if (val1 > t->value)
		{
			insert(val1, t->right);
		}
	}

	// Tim kiem nut
	Node* search(int val2, Node* t)
	{
		if (t == NULL)
			return NULL;

		if (val2 == t->value)
			return t;
		else if (val2 < t->value)
			return search(val2, t->left);
		else
			return search(val2, t->right);
	}
};

//3 function dungf ddeer duejet cay
//  (Preorder)
void PREORDER_travl(Node* t)
{
	if (t == NULL)
		return;

	cout << t->value << " ";
	PREORDER_travl(t->left);
	PREORDER_travl(t->right);
}

//  (Inorder)
void INORDER_travl(Node* t)
{
	if (t == NULL)
		return;

	INORDER_travl(t->left);
	cout << t->value << " ";
	INORDER_travl(t->right);
}

//  (Postorder)
void POSTORDER_travl(Node* t)
{
	if (t == NULL)
		return;

	POSTORDER_travl(t->left);
	POSTORDER_travl(t->right);
	cout << t->value << " ";
}

int main()
{
	BSTree bst;

	bst.insert(5);
	bst.insert(6);
	bst.insert(3);
	bst.insert(8);
	bst.insert(7);
	bst.insert(4);
	bst.insert(2);

	Node* root = bst.search(5);

	cout << "Duyet cay thu tu truoc:" << endl;
	PREORDER_travl(root);
	cout << endl;

	cout << "Duyet cay thu tu giua:" << endl;
	INORDER_travl(root);
	cout << endl;

	cout << "Duyet cay thu tu sau:" << endl;
	POSTORDER_travl(root);
	cout << endl;

	// Tim kiem
	Node* n1 = bst.search(4);
	Node* n2 = bst.search(9);

	if (n1 != NULL)
		cout << "Node co gia tri = 4 la " << n1->value << endl;

	if (n2 == NULL)
		cout << "Khong tim thay node co gia tri = 9" << endl;

	// Lam rong cay
	bst.makeEmpty();
	if (bst.isEmpty())
		cout << "Cay da bi xoa rong" << endl;

	return 0;
}
