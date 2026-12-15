#ifndef BST_H
#define BST_H

#include "pasien.h"

/* Binary Search Tree pasien, key = nomor rekam medis.
   Node menyimpan alamat elemen pada list pasien (tidak menyalin data). */
struct NodeBST;
typedef NodeBST *adrNode;

struct NodeBST {
    adrPasien info;
    adrNode left;
    adrNode right;
};

/* I.S. : sembarang. F.S. : tree kosong (root = nullptr) */
void createBST(adrNode &root);

/* I.S. : p terdefinisi. F.S. : mengembalikan node baru berisi p, left = right = nullptr */
adrNode createNodeBST(adrPasien p);

/* I.S. : root mungkin kosong. F.S. : p tersisip pada posisi yang benar menurut noRM */
void insertBST(adrNode &root, adrPasien p);

/* I.S. : root mungkin kosong. F.S. : mengembalikan alamat pasien dengan noRM tertentu, nullptr jika tidak ada */
adrPasien searchBST(adrNode root, int noRM);

/* I.S. : root mungkin kosong. F.S. : seluruh pasien tercetak terurut menaik berdasarkan noRM */
void inorderBST(adrNode root);

#endif
