#include <iostream>
#include <string>
#include <queue>
using namespace std;

struct Node {
    int label;                              // ganti char -> int biar bisa simpan 20, 15, dll
    Node *right, *left, *parent;
};

Node *root, *nodeBaru, *cur, *temp;
bool cari;

bool emptyTree() {
    if (root == NULL) { return true; } else { return false; }
}

void createTree(int label) {                // parameter ikut ganti jadi int
    if (root != NULL) {
        cout << "Tree sudah dibuat" << endl;
    } else {
        root = new Node();
        root->label  = label;
        root->left   = NULL;
        root->right  = NULL;
        root->parent = NULL;
        cout << label << " Berhasil menjadi root" << endl;
    }
}

Node *Insert(int label, Node *node, string child) {  // parameter ikut ganti jadi int
    if (emptyTree()) {
        cout << "Tree Masih kosong, Tolong dibuat lah!!" << endl;
        return NULL;
    } else {
        if (child == "left") {
            if (node->left != NULL) {
                cout << "Anak bagian kiri dari node " << node->label << " sudah ada isinya!!" << endl;
                return NULL;
            } else {
                nodeBaru = new Node();
                nodeBaru->label  = label;
                nodeBaru->left   = NULL;
                nodeBaru->right  = NULL;
                nodeBaru->parent = node;
                node->left = nodeBaru;
                cout << "Label " << label << " Berhasil dibuat di anak kiri dari node " << node->label << endl;
            }
        } else if (child == "right") {
            if (node->right != NULL) {
                cout << "Anak bagian kanan dari node " << node->label << " sudah ada isinya!!" << endl;
                return NULL;
            } else {
                nodeBaru = new Node();
                nodeBaru->label  = label;
                nodeBaru->left   = NULL;
                nodeBaru->right  = NULL;
                nodeBaru->parent = node;
                node->right = nodeBaru;
                cout << "Label " << label << " Berhasil dibuat di anak kanan dari node " << node->label << endl;
            }
        }
    }
    return nodeBaru;
}

// Fungsi Batas Kedalaman (Minimum Depth)
// BFS: jelajah level per level, berhenti saat menemukan leaf pertama
int minDepth(Node *node) {
    if (node == NULL) {
        return 0;                               // tree kosong
    }
    queue< pair<Node*, int> > q;                // antrian {node, depth}
    q.push(make_pair(node, 1));                 // mulai dari root, depth = 1

    while (!q.empty()) {
        Node *cur = q.front().first;            // ambil node
        int depth = q.front().second;           // ambil depth-nya
        q.pop();                                // hapus dari antrian

        if (cur->left == NULL && cur->right == NULL) {
            return depth;                       // leaf ditemukan = jalur terpendek
        }
        if (cur->left  != NULL) q.push(make_pair(cur->left,  depth + 1));
        if (cur->right != NULL) q.push(make_pair(cur->right, depth + 1));
    }
    return -1;
}

int main() {
    Node *node20;

    cout << "Membuat Tree\n";
    createTree(3);                              // root  = 3

    Insert(9,  root,   "left");                // kiri  root  = 9
    node20 = Insert(20, root,   "right");      // kanan root  = 20

    Insert(15, node20, "left");                // kiri  20    = 15
    Insert(7,  node20, "right");               // kanan 20    = 7

    cout << "\nBatas Kedalaman (Minimum Depth) = " << minDepth(root) << endl;

    return 0;
}