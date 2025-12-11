#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

bool deleted = false;
bool changed = false;

struct Node {
	int level;
	string info;
	Node* firstChild;
	Node* nextSibling;
};

Node* newNode(int level, string info)
{
	Node* temp = new Node;
	temp->level = level;
	temp->info = info;
	temp->firstChild = nullptr;
	temp->nextSibling = nullptr;

	return temp;
}

Node* insertLeft(Node* node, int level, string info) {
	Node* newnode = newNode(level, info);
	node->firstChild = newnode;

	return newnode;
}

Node* insertRight(Node* node, int level, string info) {
	Node* newnode = newNode(level, info);
	node->nextSibling = newnode;

	return newnode;
}

struct NodeS {
	Node* node;
	NodeS* next;
};
NodeS* top = nullptr;

void push(Node* node) {
	NodeS* temp = new NodeS();
	if (!temp) {
		cout << "Overflow" << endl;
		exit(1);
	}
	temp->node = node;
	temp->next = top;
	top = temp;
}

bool isEmptyS() {
	return top == nullptr;
}

Node* peek() {
	if (!isEmptyS())
		return top->node;
	else {
		cout << "Underflow" << endl;
		exit(1);
	}		
}

Node* pop() {
	NodeS* temp;
	Node* node;
	if (!top) {
		cout << "Underflow" << endl;
		exit(1);
	}
	else {
		temp = top;
		top = top->next;
		node = temp->node;
		temp->next = nullptr;
		delete temp;
		return node;
	}
}

void displayS() {
	struct NodeS* temp;
	if (!top) {
		cout << "Underflow" << endl;
		//exit(1);
	}
	else {
		temp = top;
		while (temp) {
			cout << temp->node->info << " ";
			temp = temp->next;
		}
	}
}

NodeS* front = nullptr;
NodeS* rear = nullptr;

bool isEmptyQ()
{
	if (front == nullptr && rear == nullptr)
		return true;
	else
		return false;
}

void insert(Node* node)
{
	NodeS* temp = new NodeS();
	temp->node = node;
	temp->next = nullptr;

	if (front == nullptr)
	{
		front = temp;
	}
	else
	{
		rear->next = temp;
	}
	rear = temp;
}

Node* deleteQ()
{
	Node* node = nullptr;
	if (isEmptyQ())
		cout << "Underflow" << endl;
	else
		if (front == rear)
		{
			node = front->node;
			front->node = nullptr;
			delete front;
			front = rear = nullptr;
		}
		else
		{
			NodeS* temp = front;
			node = temp->node;
			temp->node = nullptr;
			front = front->next;
			delete temp;
		}
	return node;
}

Node* frontQ()
{
	if (isEmptyQ())
		cout << "Underflow" << endl;
	else
		return front->node;
}

void displayQ()
{
	if (isEmptyQ())
		cout << "Underflow" << endl;
	else
	{
		NodeS* temp = front;
		while (temp)
		{
			cout << temp->node << " ";
			temp = temp->next;
		}
	}
}

Node* createTree(string txtFile) {
	changed = true;
	Node* root = nullptr;
	string ps;
	ifstream readTxt(txtFile);
	while (getline(readTxt, ps)) {
		Node* curr = root, * prev1 = root;
		string f;
		istringstream readStr(ps);
		while (getline(readStr, f, ' ')) {
			Node* prev = nullptr;
			if (!root) {
				root = newNode(0, f);
				curr = root;
				prev1 = root;
			}
			if (!curr) {
				curr = prev1;
				insertLeft(curr, 0, f);
				curr = curr->firstChild;
			}
			else {
				while (curr) {
					if (curr->info == f) {
						break;
					}
					prev = curr;
					curr = curr->nextSibling;
				}
				if (!curr) {
					curr = prev;
					insertRight(curr, 0, f);
					curr = curr->nextSibling;
				}
			}
			prev1 = curr;
			curr = curr->firstChild;
		}
	}
	readTxt.close();

	return root;
}

Node* addToTree(Node* root) {
	cout << "Dodaj: ";
	changed = true;
	deleted = false;
	Node* curr = root, * prev1 = root;
	string ps, f;
	getline(cin, ps);
	istringstream readStr(ps);
	while (getline(readStr, f, ' ')) {
		Node* prev = nullptr;
		if (!root) {
			root = newNode(0, f);
			curr = root;
			prev1 = root;
		}
		/*else if (curr == root && curr->info != f) {			ovaj deo sam naknadno dodao
			cout << "Pogresan unos" << endl;
			return root;
		}*/
		if (!curr) {
			curr = prev1;
			insertLeft(curr, 0, f);
			curr = curr->firstChild;
		}
		else {
			while (curr) {
				if (curr->info == f) {
					break;
				}
				prev = curr;
				curr = curr->nextSibling;
			}
			if (!curr) {
				curr = prev;
				insertRight(curr, 0, f);
				curr = curr->nextSibling;
			}
		}
		prev1 = curr;
		curr = curr->firstChild;
	}

	return root;
}

Node* removeFromTree(Node* root) {
	if (!root) {
		cout << "Stablo je prazno" << endl;
		return root;
	}
	cout << "Ukloni: ";
	changed = true;
	Node* curr = root, * crit = root, * prev = nullptr, * par = nullptr;
	string ps, f;
	getline(cin, ps);
	istringstream readStr(ps);
	while (getline(readStr, f, ' ')) {
		Node* st = curr;
		while (curr) {
			if (curr->info == f) {
				if (st != curr || st == curr && curr->nextSibling != nullptr) {
					crit = curr;
					par = prev;
				}
				prev = curr;
				curr = curr->firstChild;
				break;
			}
			curr = curr->nextSibling;
		}
		/*if (!curr) {								ovaj deo sam naknadno dodao
			cout << "Pogresan unos" << endl;
			return root;
		}*/
	}
	curr = crit;
	if (par)
		if (par->firstChild == curr) {
			par->firstChild = curr->nextSibling;
		}
		else {
			Node* sib = par->firstChild;
			while (sib->nextSibling != curr) {
				sib = sib->nextSibling;
			}
			sib->nextSibling = curr->nextSibling;
		}
	while (curr) {
		Node* temp = curr;
		curr = curr->firstChild;
		temp->firstChild = nullptr;
		temp->nextSibling = nullptr;
		delete temp;
	}
	if (!par)
		deleted = true;

	return root;
}

//void preorder(Node* root) {
//	push(root);
//	if (!root)
//		return;
//	while (!isEmpty()) {
//		Node* node = pop();
//		while (node) {
//			cout << node->info;
//			if (node->nextSibling)
//				push(node->nextSibling);
//			node = node->firstChild;
//		}
//	}
//}

void printTree(Node* root) {
	push(root);
	if (!root) {
		cout << "Stablo je prazno";
		return;
	}
	while (!isEmptyS()) {
		Node* node = pop();
		while (node) {
			cout << node->info << ' ';
			if (node->nextSibling) {
				push(node->nextSibling);
			}
			node = node->firstChild;
		}
	}
}

void deleteTree(Node* root) {
	push(root);
	if (!root) {
		cout << "Stablo je prazno" << endl;
		return;
	}
	changed = true;
	while (!isEmptyS()) {
		Node* node = pop();
		while (node) {
			Node* temp = node;
			if (node->nextSibling) {
				push(node->nextSibling);
			}
			node = node->firstChild;
			temp->firstChild = nullptr;
			temp->nextSibling = nullptr;
			delete temp;
		}
	}
	cout << "Stablo je obrisano" << endl;
}

bool** convertToGraph(Node* root, int& n, NodeS*& list) {
	changed = false;

	//NodeS* list = nullptr;
	NodeS* temp, * prev = nullptr;
	push(root);
	if (!root) {
		cout << "Stablo i graf su prazni" << endl;
		return nullptr;
	}
	list = new NodeS;
	list->node = root;
	list->next = nullptr;
	while (!isEmptyS()) {
		Node* node = pop();	

		while (node) {

			temp = list;

			while (temp) {
				if (temp->node->info == node->info) {
					break;
				}
				prev = temp;
				temp = temp->next;
			}
			if (!list->next && !temp) {
				temp = new NodeS;
				temp->node = node;
				temp->next = nullptr;
				list->next = temp;
			}
			else if (!temp) {
				temp = new NodeS;
				temp->node = node;
				temp->next = nullptr;
				prev->next = temp;
			}

			if (node->nextSibling)
				push(node->nextSibling);
			node = node->firstChild;
		}
	}
	n = 0;
	temp = list;
	while (temp) {
		n++;
		temp = temp->next;
	}
	//cout << cnt << "brojac";

	bool** a = new bool* [n];
	for (int i = 0; i < n; i++) {
		a[i] = new bool[n];
		for (int j = 0; j < n; j++) {
			a[i][j] = false;
		}
	}
	
	Node* next = root;
	insert(root);
	while (!isEmptyQ()) {
		NodeS* temp = list;
		int i = 0;
		next = deleteQ();
		Node* ch = next->firstChild;
		while (temp) {
			if (next->info == temp->node->info) {
				break;
			}
			i++;
			temp = temp->next;
		}
		while (ch) {
			NodeS* temp1 = list;
			int j = 0;
			while (temp1) {
				if (ch->info == temp1->node->info) {
					break;
				}
				j++;
				temp1 = temp1->next;
			}
			ch = ch->nextSibling;
			a[i][j] = true;
			//cout << "i=" << i << " j=" << j << endl;
		}
		if (next->firstChild)
			insert(next->firstChild);
		if (next->nextSibling)
			insert(next->nextSibling);
	}
	cout << "Stablo je konvertovano u graf" << endl;

	return a;
}

void printGraph(bool** a, NodeS* list, int n) {			//BFS
	if (changed) {
		cout << "Stablo je izmenjeno, a nije konvertovano u graf" << endl;
		return;
	}
	
	bool* v = new bool[n];
	for (int i = 0; i < n; i++) {
		v[i] = false;
	}

	if (!list) {
		cout << "Graf je prazan" << endl;
		return;
	}

	cout << "Graf: ";

	v[0] = true;
	insert(list->node);

	while (!isEmptyQ()) {
		Node* temp = deleteQ();

		cout << temp->info << " ";

		NodeS* temp1 = list;
		int j = 0;
		
		while (temp1) {
			if (temp->info == temp1->node->info) {
				break;
			}
			j++;
			temp1 = temp1->next;
		}

		for (int i = 0; i < n; i++) {
			if (a[j][i] && !v[i]) {
				temp1 = list;
				for (int j = 0; j < i; j++)
					temp1 = temp1->next;
				insert(temp1->node);
				v[i] = true;
			}
		}
	}
	cout << endl;

	delete[] v;
}

bool detectCycle(bool** a, int n) {			//Warshall
	if (changed) {
		cout << "Stablo je izmenjeno, a nije konvertovano u graf" << endl;
		return false;
	}

	if (!a) {
		cout << "Graf je prazan" << endl;
		return false;
	}

	bool** p = a;
	for (int k = 0; k < n; k++)
		for (int i = 0; i < n; i++)
			if (p[i][k])
				for (int j = 0; j < n; j++)
					p[i][j] = p[i][j] || p[k][j];
			/*for (int j = 0; j < n; j++)
				p[i][j] = p[i][j] || p[i][k] && p[k][j];*/
	for (int i = 0; i < n; i++) {
		if (p[i][i]) {
			cout << "Graf je ciklican" << endl;
			return true;
		}
	}
	cout << "Graf je aciklican" << endl;
	return false;
}

bool isCyclic(bool** a, NodeS* list, int n) {
	if (changed) {
		cout << "Stablo je izmenjeno, a nije konvertovano u graf" << endl;
		return false;
	}

	if (!a) {
		cout << "Graf je prazan" << endl;
		return false;
	}
	
	bool* v = new bool[n];
	for (int i = 0; i < n; i++) {
		v[i] = false;
	}

	int* p = new int[n];
	for (int i = 0; i < n; i++) {
		p[i] = -1;
	}

	v[0] = true;
	insert(list->node);

	while (!isEmptyQ()) {

		Node* temp = deleteQ();

		NodeS* temp1 = list;
		int j = 0;
		while (temp1) {
			if (temp->info == temp1->node->info) {
				break;
			}
			j++;
			temp1 = temp1->next;
		}

		for (int i = 0; i < n; i++) {
			if (a[j][i] && !v[i]) {
				temp1 = list;
				for (int k = 0; k < i; k++)
					temp1 = temp1->next;
				v[i] = true;
				insert(temp1->node);
				p[i] = j;
			}
			else if (p[j] != i) {
				while (!isEmptyQ()) deleteQ();
				cout << "Graf je ciklican" << endl;
				return true;
			}
		}
	}
	delete[] v;
	delete[] p;

	cout << "Graf je aciklican" << endl;
	return false;
}

int main() {

	Node* root = createTree("program_stack.txt");

	cout << "Pocetno stablo: ";
	printTree(root);
	cout << endl << endl;

	int n = 0;
	NodeS* list = nullptr;
	bool** a = nullptr;

	//for (int i = 0; i < n; i++) {
	//	for (int j = 0; j < n; j++)
	//		cout << a[i][j] << ' ';
	//	cout << endl;
	//}

	bool end = false;

	while (!end) {

		cout << "Izaberite operaciju:" << endl;
		cout << "1) Ucitaj stablo" << endl;
		cout << "2) Dodavanje u stablo" << endl;
		cout << "3) Uklanjanje iz stabla" << endl;
		cout << "4) Ispis stabla" << endl;
		cout << "5) Brisanje stabla" << endl;
		cout << "6) Konverzija u graf" << endl;
		cout << "7) Ispis grafa" << endl;
		cout << "8) Detekcija ciklusa" << endl;
		cout << "0) Izlazak iz programa" << endl;
		cout << endl;

		cout << "Operacija: ";
		int x;
		cin >> x;

		switch (x) {
		case 1:
			root = createTree("program_stack.txt");
			cout << "Stablo je ucitano" << endl;
			break;
		case 2:
			cin.get();
			root = addToTree(root);
			break;
		case 3:
			cin.get();
			removeFromTree(root);
			if (deleted) root = nullptr;
			break;
		case 4:
			if (root) cout << "Stablo: ";
			printTree(root);
			cout << endl;
			break;
		case 5:
			deleteTree(root);
			root = nullptr;
			list = nullptr;
			break;
		case 6:
			a = convertToGraph(root, n, list);
			//root = nullptr;
			break;
		case 7:
			printGraph(a, list, n);
			break;
		case 8:
			detectCycle(a, n);
			//isCyclic(a, list, n);
			break;
		case 0:
			end = true;
			break;
		default:
			cout << "Nepravilan unos!" << endl;
			break;
		}

		cout << endl;
	}

	return 0;
}