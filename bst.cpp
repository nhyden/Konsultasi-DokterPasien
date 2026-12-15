#include "bst.h"

void createBST(adrNode &root) {
    root = nullptr;
}

adrNode createNodeBST(adrPasien p) {
    adrNode n = new NodeBST;
    n->info = p;
    n->left = nullptr;
    n->right = nullptr;
    return n;
}

void insertBST(adrNode &root, adrPasien p) {
    if (root == nullptr) {
        root = createNodeBST(p);
    } else if (p->info.noRM < root->info->info.noRM) {
        insertBST(root->left, p);
    } else if (p->info.noRM > root->info->info.noRM) {
        insertBST(root->right, p);
    }
}

adrPasien searchBST(adrNode root, int noRM) {
    adrNode cur = root;
    adrPasien hasil = nullptr;
    while (cur != nullptr && cur->info->info.noRM != noRM) {
        if (noRM < cur->info->info.noRM) {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }
    if (cur != nullptr) {
        hasil = cur->info;
    }
    return hasil;
}

void inorderBST(adrNode root) {
    if (root != nullptr) {
        inorderBST(root->left);
        cout << "  RM " << root->info->info.noRM << " | " << root->info->info.nama
             << " | usia " << root->info->info.usia << "\n";
        inorderBST(root->right);
    }
}
