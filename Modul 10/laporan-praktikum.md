# <h1 align="center">Laporan Praktikum Modul 10 - Tree</h1>
<p align="center">Andika Rofif Sulistyawan - 109082500013</p>

## Dasar Teori

### A. Struktur Data Tree

Struktur data tree atau pohon merupakan struktur data non-linear yang digunakan untuk menyimpan dan mengorganisasikan data secara hierarkis. Berbeda dengan struktur data linear yang menyimpan elemen secara berurutan, tree memiliki hubungan bertingkat antara elemen-elemen penyusunnya. Setiap elemen dalam tree disebut node atau simpul, sedangkan hubungan yang menghubungkan antarnode disebut edge atau ruas. Struktur pohon dapat dianalisis melalui hubungan antarsimpul, notasi tingkat, dan kedalaman untuk memahami susunan hierarkinya[1]

### B. Istilah dan Komponen pada Tree

Dalam struktur data tree, terdapat beberapa istilah penting untuk menjelaskan hubungan antarnode. Root merupakan node paling atas yang tidak memiliki parent. Parent adalah node yang memiliki satu atau lebih child, sedangkan child merupakan node yang berada langsung di bawah parent. Node yang memiliki parent yang sama disebut sibling. Node yang tidak memiliki child disebut leaf, sementara node yang masih memiliki child disebut internal node. Path merupakan jalur yang menghubungkan beberapa node dalam tree. Setiap node memiliki tingkat (level) berdasarkan jaraknya dari root, sedangkan tinggi tree ditentukan berdasarkan jalur terpanjang dari root menuju leaf[2]

### C. Binary Tree

Binary Tree atau pohon biner merupakan jenis tree yang setiap node-nya memiliki paling banyak dua child, yaitu left child dan right child. Kedua child tersebut membentuk subtree kiri dan subtree kanan. Struktur binary tree memungkinkan data disusun secara hierarkis dengan banyaknya child yang dibatasi sehingga berbagai operasi pengolahan data dapat dilakukan berdasarkan hubungan antarnode. Binary tree juga dapat memiliki bentuk yang seimbang maupun tidak seimbang, yang dapat memengaruhi efisiensi proses pencarian data[2]

### D. Binary Search Tree

Binary Search Tree (BST) merupakan pengembangan dari binary tree yang menerapkan aturan pengurutan nilai pada setiap node. Nilai pada left subtree harus lebih kecil daripada nilai parent, sedangkan nilai pada right subtree harus lebih besar. Aturan tersebut berlaku secara rekursif pada seluruh subtree. Dengan susunan tersebut, proses pencarian data dapat dilakukan dengan membandingkan nilai yang dicari terhadap nilai pada node saat ini, kemudian melanjutkan pencarian ke subtree kiri atau kanan sesuai hasil perbandingan

### E. Tree Traversal

Tree traversal merupakan proses mengunjungi setiap node dalam tree dengan urutan tertentu. Terdapat tiga teknik traversal yang umum digunakan, yaitu preorder, inorder, dan postorder. Pada preorder, node dikunjungi dengan urutan root, left subtree, kemudian right subtree. Pada inorder, urutannya adalah left subtree, root, kemudian right subtree. Khusus pada BST, traversal inorder menghasilkan data dalam urutan menaik (ascending) karena nilai pada subtree kiri lebih kecil dan nilai pada subtree kanan lebih besar daripada root. Sementara itu, postorder mengunjungi left subtree, right subtree, kemudian root

### F. Rekursi

Rekursi merupakan teknik pemrograman ketika sebuah subprogram memanggil dirinya sendiri untuk menyelesaikan masalah yang dibagi menjadi submasalah lebih kecil. Subprogram rekursif memiliki dua komponen utama, yaitu base case sebagai kondisi penghentian pemanggilan dan recursive case sebagai bagian yang melakukan pemanggilan subprogram kembali dengan parameter yang mengarah pada base case. Dalam implementasi tree, rekursi dapat digunakan untuk memproses subtree kiri dan kanan dengan pola operasi yang sama. Sebagai contoh, proses traversal akan berhenti ketika pointer node bernilai `Nil`, kemudian subprogram kembali ke pemanggilan sebelumnya hingga seluruh node selesai diproses

## Guided 

### 1. Guided 1: Rekursi

**`rekursif.h`**
```h
#ifndef REKURSIF_H
#define REKURSIF_H

int pangkat_2(int x);

#endif
```

**`rekursif.cpp`**
```C++
#include "rekursif.h"

int pangkat_2(int x) {
    if (x == 0) {
        return 1;
    } else {
        return 2 * pangkat_2(x - 1);
    }
}
```

**`main.cpp`**
```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }
    
    return 0;
}
```

Program di atas adalah program yang mempraktikkan penggunaan fungsi rekursif untuk menghitung nilai 2^x. File `rekursif.h` berisi deklarasi fungsi `pangkat_2(int x)` agar fungsi tersebut bisa digunakan dari file lain. File `rekursif.cpp` berisi implementasi fungsi `pangkat_2(int x)` tersebut. Ketika nilai `x` sama dengan 0, fungsi mengembalikan nilai 1 sebagai base case. Untuk nilai selain 0, fungsi mengembalikan `2 * pangkat_2(x - 1)`, sehingga setiap pemanggilan mengurangi nilai parameter satu per satu sampai mencapai base case

### 2. Guided 2: Binary Search Tree (BST) dengan Linked List

**`bst.h`**
```h
#ifndef BST_H
#define BST_H
#define Nil NULL

using namespace std;

typedef struct BST *node;

struct BST {
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);

#endif
```

**`bst.cpp`**
```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```

**`main.cpp`**
```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```

Program di atas adalah program yang mengimplementasikan BST menggunakan linked list dengan setiap node menyimpan atribut `angka` serta pointer `left` dan `right`. File `bst.h` mendefinisikan struct `BST`, `node` sebagai alias struct `BST`, `BinTree` sebagai alias `node`, serta prototype seluruh function dan procedure. File tersebut juga mendefinisikan `Nil` sebagai alias `NULL` untuk penanda pointer kosong. File `bst.cpp` berisi implementasi operasi BST. Fungsi `isEmpty` memeriksa apakah tree kosong. Prosedur `createTree` menginisialisasi root dengan `Nil`. Fungsi `alokasi` membuat node baru dan menginisialisasi left child dan right child menjadi `Nil`. Prosedur `dealokasi` membebaskan memori node. Prosedur `insertNode` membandingkan nilai node baru dengan node saat ini: nilai yang lebih kecil diteruskan ke left subtree dan nilai yang lebih besar ke right subtree. Jika nilainya sama, node baru tidak dimasukkan dan memorinya langsung dibebaskan agar tidak terjadi memory leak akibat alokasi node duplikat. Fungsi `searchByData` mencari nilai dengan membandingkannya terhadap node saat ini lalu bergerak ke kiri atau kanan sesuai aturan BST. Saat data ditemukan, program menampilkan nilai node, parent, sibling, serta child kiri dan kanan jika ada. Prosedur `preOrder`, `inOrder`, dan `postOrder` menerapkan tiga pola traversal secara rekursif. Fungsi `deleteNode` menangani empat kondisi: node berupa leaf, hanya mempunyai right child, hanya mempunyai left child, atau mempunyai dua child. Untuk kondisi dua child, nilai node diganti dengan nilai terkecil pada right subtree, yang diperoleh melalui fungsi `mostLeft`, kemudian node successor tersebut dihapus dari subtree kanan. Fungsi `mostLeft` dan `mostRight` masing-masing menelusuri child kiri dan kanan sampai node paling ujung. Prosedur `deleteTree` menghapus seluruh node secara rekursif. Fungsi `size` menghitung banyaknya node dengan menjumlahkan satu node saat ini, ukuran left subtree, dan ukuran right subtree. Fungsi `height` menghitung banyak level maksimum: tree kosong menghasilkan 0, leaf menghasilkan 1, dan tree lain menghasilkan 1 ditambah tinggi subtree yang lebih tinggi

## Unguided 

### 1. Unguided 1: Implementasi Binary Search Tree dengan Linked List

#### Soal
Buatlah ADT Binary Search Tree menggunakan Linked list sebagai berikut di dalam file "bstree.h": 
```text
Type infotype: integer
Type address : pointer to Node
Type Node:  <
    info : infotype
    left, right : address
>
function alokasi( x : infotype ) → address
procedure insertNode( input/output root : address, input x : infotype )
function findNode( x : infotype, root : address )→address 
procedure printInorder( input root : address )
```

Buatlah implementasi ADT Binary Search Tree pada file "bstree.cpp" dan cobalah hasil implementasi ADT pada file "main.cpp"

```C++
#include <iostream> 
#include "bstree.h" 
using namespace std;  
int main() { 
    cout << "Hello World" << endl; 
    address root = Nil; 
    insertNode(root,1); 
    insertNode(root,2); 
    insertNode(root,6); 
    insertNode(root,4); 
    insertNode(root,5); 
    insertNode(root,3); 
    insertNode(root,6); 
    insertNode(root,7); 
    printInorder(root); 
    return 0; 
} 
```

#### Jawaban
**`bstree.h`**
```h
#ifndef BSTREE_H
#define BSTREE_H

#define Nil NULL

typedef int infotype;

struct Node {
    infotype info;
    Node* left;
    Node* right;
};

typedef Node* address;

address alokasi(infotype x);
void insertNode(address& root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

#endif
```

**`bstree.cpp`**
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address p = new Node;

    p->info = x;
    p->left = Nil;
    p->right = Nil;

    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    }

    if (root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
```

**`main.cpp`**
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root,1);
    insertNode(root,2);
    insertNode(root,6);
    insertNode(root,4);
    insertNode(root,5);
    insertNode(root,3);
    insertNode(root,6);
    insertNode(root,7);
    printInorder(root);
    return 0;
}
```

#### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/andikarofifsulistyawan/CAK2EAB4-praktikum-struktur-data/blob/main/Modul%2010/Unguided/Output/output-unguided1-1.png)

Program di atas adalah program ADT BST dengan representasi linked list. File `bstree.h` berperan sebagai file header. Di dalamnya, `infotype` didefinisikan sebagai alias untuk tipe data `int`, `address` didefinisikan sebagai alias untuk pointer ke struct `Node`, dan setiap struct `Node` memiliki atribut `info`, `left`, serta `right`. Selain itu, di dalamnya, juga dideklarasikan empat subprogram yang diminta, yaitu `alokasi`, `insertNode`, `findNode`, dan `printInorder`

File `bstree.cpp` adalah file implementasi untuk setiap subprogram yang dideklarasikan dalam file header. Fungsi `alokasi` membuat node baru, menyimpan nilai `x` ke dalam `info`, dan menginisialisasi left child serta right child dengan `Nil`. Prosedur `insertNode` menyisipkan data secara rekursif. Apabila root kosong, node baru ditempatkan sebagai root; apabila nilainya lebih kecil dari `info` node saat ini, penyisipan dilanjutkan ke left subtree; dan apabila nilainya lebih besar, penyisipan dilanjutkan ke right subtree. Nilai duplikat diabaikan sehingga setiap nilai hanya disimpan satu kali. Fungsi `findNode` mengembalikan address node ketika nilai ditemukan dan mengembalikan `Nil` jika pencarian mencapai subtree yang kosong. Prosedur `printInorder` mengunjungi left subtree, mencetak `info` node saat ini, lalu mengunjungi right subtree

Terakhir, file `main.cpp` adalah file driver yang menjalankan implementasi dalam file `bstree.cpp`. Program awalnya membuat root kosong dan memasukkan nilai `1, 2, 6, 4, 5, 3, 6, 7`. Nilai `6` yang dimasukkan untuk kedua kalinya diabaikan karena sudah ada. Setelah itu, `printInorder` menampilkan isi BST secara menaik, yaitu `1 - 2 - 3 - 4 - 5 - 6 - 7 -`

### 2. Unguided 2: Penambahan Fungsi hitungJumlahNode, hitungTotalInfo, hitungKedalaman pada ADT Sebelumnya

#### Soal
Buatlah fungsi untuk menghitung jumlah node dengan fungsi berikut.

fungsi hitungJumlahNode( root:address ) : integer<br>
/* fungsi mengembalikan integer banyak node yang ada di dalam BST*/

fungsi hitungTotalInfo( root:address, start:integer ) : integer<br>
/* fungsi mengembalikan jumlah (total) info dari node-node yang ada di dalam BST*/

fungsi hitungKedalaman( root:address, start:integer ) : integer<br>
/* fungsi rekursif mengembalikan integer kedalaman maksimal dari binary tree */

```C++
int main() { 
    cout << "Hello World" << endl; 
    address root = Nil; 
    insertNode(root,1); 
    insertNode(root,2); 
    insertNode(root,6); 
    insertNode(root,4); 
    insertNode(root,5); 
    insertNode(root,3); 
    insertNode(root,6); 
    insertNode(root,7); 
    InOrder(root); 
    cout<<"\n"; 
    cout<<"kedalaman : "<<hitungKedalaman(root,0)<<endl; 
    cout<<"jumlah Node : "<<hitungJumlahNode(root)<<endl; 
    cout<<"total : "<<hitungTotalInfo(root,0)<<endl; 
    return 0; 
}
```

#### Jawaban
**`bstree.h`**
```h
#ifndef BSTREE_H
#define BSTREE_H

#define Nil NULL

typedef int infotype;

struct Node {
    infotype info;
    Node* left;
    Node* right;
};

typedef Node* address;

address alokasi(infotype x);
void insertNode(address& root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

#endif
```

**`bstree.cpp`**
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address p = new Node;

    p->info = x;
    p->left = Nil;
    p->right = Nil;

    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    }

    if (root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }

    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }

    start += root->info;

    return start + hitungTotalInfo(root->left, 0) + hitungTotalInfo(root->right, 0);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }

    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);

    if (kiri > kanan) {
        return kiri;
    } else {
        return kanan;
    }
}
```

**`main.cpp`**
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root,1);
    insertNode(root,2);
    insertNode(root,6);
    insertNode(root,4);
    insertNode(root,5);
    insertNode(root,3);
    insertNode(root,6);
    insertNode(root,7);
    printInorder(root);
    cout<<"\n";
    cout<<"kedalaman : "<<hitungKedalaman(root,0)<<endl;
    cout<<"jumlah Node : "<< hitungJumlahNode(root)<<endl;
    cout<<"total : "<< hitungTotalInfo(root,0)<<endl;
    return 0;
}
```

#### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/andikarofifsulistyawan/CAK2EAB4-praktikum-struktur-data/blob/main/Modul%2010/Unguided/Output/output-unguided2-1.png)


Program di atas merupakan lanjutan dari program unguided 1 dengan menambahkan tiga fungsi rekursif, yakni `hitungJumlahNode`, `hitungTotalInfo`, dan `hitungKedalaman`. Fungsi `hitungJumlahNode` mengembalikan 0 ketika menerima subtree kosong. Jika node tersedia, fungsi mengembalikan 1 ditambah banyaknya node pada left subtree dan right subtree. Dengan cara tersebut, seluruh node dihitung tepat satu kali. Fungsi `hitungTotalInfo` menghitung total nilai `info` pada semua node. Parameter `start` berperan sebagai nilai awal penjumlahan. Jika subtree kosong, fungsi mengembalikan nilai parameter `start`; jika tidak, nilai `info` node saat ini ditambahkan ke `start`, lalu hasil penjumlahan dari kedua subtree ditambahkan. Fungsi `hitungKedalaman` membandingkan kedalaman maksimum left subtree dan right subtree. Parameter `start` bertambah satu setiap kali penelusuran turun satu level. Ketika pointer mencapai `Nil`, nilai `start` dikembalikan

### 3. Unguided 3: Penambahan Prosedur untuk Print Tree secara Preorder serta Postorder pada ADT Sebelumnya

#### Soal
Print tree secara pre-order dan post-order.

#### Jawaban
**`bstree.h`**
```h
#ifndef BSTREE_H
#define BSTREE_H

#define Nil NULL

typedef int infotype;

struct Node {
    infotype info;
    Node* left;
    Node* right;
};

typedef Node* address;

address alokasi(infotype x);
void insertNode(address& root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);
void printPreorder(address root);
void printPostorder(address root);

#endif
```

**`bstree.cpp`**
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

address alokasi(infotype x) {
    address p = new Node;

    p->info = x;
    p->left = Nil;
    p->right = Nil;

    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    }

    if (root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }

    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }

    start += root->info;

    return start + hitungTotalInfo(root->left, 0) + hitungTotalInfo(root->right, 0);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }

    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);

    if (kiri > kanan) {
        return kiri;
    } else {
        return kanan;
    }
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```

**`main.cpp`**
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root,6);
    insertNode(root,4);
    insertNode(root,7);
    insertNode(root,2);
    insertNode(root,5);
    insertNode(root,1);
    insertNode(root,3);
    cout << "Preorder:" << endl;
    printPreorder(root);
    cout << endl;
    cout << "Postorder:" << endl;
    printPostorder(root);
    return 0;
}
```

#### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/andikarofifsulistyawan/CAK2EAB4-praktikum-struktur-data/blob/main/Modul%2010/Unguided/Output/output-unguided3-1.png)

Program di atas adalah lanjutan dari program unguided 2 dengan menambahkan prosedur `printPreorder` dan prosedur `printPostorder`, serta sedikit mengubah isi file `main.cpp`. Program perlu menampilkan preorder dan postorder untuk tree pada ilustrasi soal. Prosedur `printPreorder` mencetak `info` pada root terlebih dahulu, kemudian memanggil dirinya untuk left subtree dan right subtree. Sebaliknya, prosedur `printPostorder` menelusuri left subtree dan right subtree terlebih dahulu, kemudian mencetak root. Kedua prosedur tersebut memiliki base case berupa kondisi `root == Nil`, yang membuat rekursi berhenti ketika mencapai child kosong

Agar struktur tree yang dibentuk sama dengan gambar pada soal, dalam file `main.cpp`, urutan argumen nilai yang dimasukkan dalam prosedur `insertNode` diubah menjadi `6, 4, 7, 2, 5, 1, 3`. Dengan susunan tersebut, hasil preorder adalah `6 - 4 - 2 - 1 - 3 - 5 - 7 -`, sedangkan hasil postorder adalah `1 - 3 - 2 - 5 - 4 - 7 - 6 -`

## Kesimpulan
Rekursi menyelesaikan masalah dengan memanggil subprogram yang sama pada submasalah lebih kecil. Agar proses berhenti, subprogram harus mempunyai base case dan recursive case yang membawa parameter menuju base case. Struktur data tree menyimpan data secara hierarkis, sedangkan Binary Tree membatasi child sebanyak maksimal dua pada setiap node. Binary Search Tree (BST) adalah ekstensi dari Binary Tree. Pada BST, nilai yang lebih kecil ditempatkan pada left subtree dan nilai yang lebih besar pada right subtree sehingga operasi pencarian dan penyisipan dapat mengikuti arah berdasarkan perbandingan nilai

## Referensi
[1] Rahmawati, E., & Azhari, D. (2024). Cara Menganalisa Tree (Stuktur Pohon) ke Dalam Bentuk Diagram Venn, Notasi Kurung, Notasi Tingkat dan Notasi Baris pada Kasus Struktur Data. *Jurnal Pendidikan Sains dan Komputer, 4*(02). https://doi.org/10.47709/jpsk.v4i02.5111

[2] Suwanty, & Pribadi, O. (2015). Metode AVL Tree untuk Penyeimbangan Tinggi Binary Tree. *Jurnal TIMES, 4*(2), 61–65. https://doi.org/10.51351/jtm.4.2.2015240