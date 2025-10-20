#include <iostream>
#include <queue>
using namespace std;

// Struktur node peserta
struct Node {
    int player;
    Node *left;
    Node *right;
    Node(int p) : player(p), left(nullptr), right(nullptr) {}
};

// Fungsi menambah peserta (insert)
Node *insertNode(Node *root, int player) {
    if (!root)
        return new Node(player);
    if (player < root->player)
        root->left = insertNode(root->left, player);
    else if (player > root->player)
        root->right = insertNode(root->right, player);
    return root;
}

// Fungsi mencari node terkecil (digunakan saat delete)
Node *findMinNode(Node *root) {
    while (root && root->left)
        root = root->left;
    return root;
}

// Fungsi menghapus peserta (misalnya kalah)
Node *deleteNode(Node *root, int player) {
    if (!root)
        return nullptr;
    if (player < root->player)
        root->left = deleteNode(root->left, player);
    else if (player > root->player)
        root->right = deleteNode(root->right, player);
    else {
        // Node ditemukan
        if (!root->left && !root->right) {
            delete root;
            return nullptr;
        } else if (!root->left) {
            Node *t = root->right;
            delete root;
            return t;
        } else if (!root->right) {
            Node *t = root->left;
            delete root;
            return t;
        } else {
            Node *succ = findMinNode(root->right);
            root->player = succ->player;
            root->right = deleteNode(root->right, succ->player);
        }
    }
    return root;
}

// Menampilkan urutan pertandingan berdasarkan babak (Level-order)
void levelOrder(Node *root) {
    if (!root) {
        cout << "(Belum ada peserta)\n";
        return;
    }
    queue<Node *> q;
    q.push(root);
    while (!q.empty()) {
        Node *cur = q.front();
        q.pop();
        cout << cur->player << " ";
        if (cur->left)
            q.push(cur->left);
        if (cur->right)
            q.push(cur->right);
    }
    cout << endl;
}

// Menghitung tinggi pohon (jumlah babak)
int height(Node *root) {
    if (!root)
        return -1;
    int hl = height(root->left);
    int hr = height(root->right);
    return 1 + (hl > hr ? hl : hr);
}

int main() {
    Node *root = nullptr;
    int pilih, x;

    do {
        cout << "\n=== SISTEM TURNAMEN BST ===\n";
        cout << "1. Tambah Peserta\n";
        cout << "2. Hapus Peserta (Kalah)\n";
        cout << "3. Lihat Urutan Pertandingan (Level-order)\n";
        cout << "4. Lihat Jumlah Babak (Height)\n";
        cout << "5. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            cout << "Masukkan nomor peserta: ";
            cin >> x;
            root = insertNode(root, x);
        } 
        else if (pilih == 2) {
            cout << "Masukkan nomor peserta yang kalah: ";
            cin >> x;
            root = deleteNode(root, x);
        } 
        else if (pilih == 3) {
            cout << "Urutan pertandingan berdasarkan babak:\n";
            levelOrder(root);
        } 
        else if (pilih == 4) {
            cout << "Jumlah babak (tinggi pohon): " << height(root) << endl;
        }
    } while (pilih != 5);

    return 0;
}