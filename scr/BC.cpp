#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define T 3

typedef struct {
    int MaSo;
    char TenCPU[50];
    int DungLuongRAM;
    int DungLuongOCung;
} MayViTinh;

typedef struct BTreeNode {
    MayViTinh keys[2 * T - 1];
    struct BTreeNode *C[2 * T];
    int n;
    bool leaf;
} BTreeNode;

BTreeNode* CreateNode(bool leaf);
void Traverse(BTreeNode* root);
MayViTinh* Search(BTreeNode* root, int MaSo);
void Insert(BTreeNode** root, MayViTinh k, bool HienThongBao);
void SplitChild(BTreeNode* x, int i, BTreeNode* y);
void InsertNonFull(BTreeNode* x, MayViTinh k);
void DeleteKey(BTreeNode** root, int MaSo);
void RemoveFromNode(BTreeNode* x, int MaSo);
void RemoveFromLeaf(BTreeNode* x, int idx);
void RemoveFromNonLeaf(BTreeNode* x, int idx);
MayViTinh GetPred(BTreeNode* x, int idx);
MayViTinh GetSucc(BTreeNode* x, int idx);
void Fill(BTreeNode* x, int idx);
void BorrowFromPrev(BTreeNode* x, int idx);
void BorrowFromNext(BTreeNode* x, int idx);
void Merge(BTreeNode* x, int idx);

void InThongTinMay(MayViTinh m);
void InTieuDeBang(void);
void InChanBang(void);
void LocTheoRAM(BTreeNode* root, int MinRAM);
void LocTheoCPU(BTreeNode* root, const char* Keyword);
void ThongKeDuLieu(BTreeNode* root, int* TongSoMay, long* TongRAM, MayViTinh* MaxHDD);

BTreeNode* CreateNode(bool leaf) {
    int i;
    BTreeNode* newNode = (BTreeNode*)malloc(sizeof(BTreeNode));
    newNode->leaf = leaf;
    newNode->n = 0;
    for (i = 0; i < 2 * T; i++) {
        newNode->C[i] = NULL;
    }
    return newNode;
}

void Traverse(BTreeNode* root) {
    int i;
    if (root == NULL) return;
    for (i = 0; i < root->n; i++) {
        if (!root->leaf) {
            Traverse(root->C[i]);
        }
        InThongTinMay(root->keys[i]);
    }
    if (!root->leaf) {
        Traverse(root->C[i]);
    }
}

MayViTinh* Search(BTreeNode* root, int MaSo) {
    int i = 0;
    if (root == NULL) return NULL;
    while (i < root->n && MaSo > root->keys[i].MaSo) {
        i++;
    }
    if (i < root->n && root->keys[i].MaSo == MaSo) {
        return &(root->keys[i]);
    }
    if (root->leaf) {
        return NULL;
    }
    return Search(root->C[i], MaSo);
}

void SplitChild(BTreeNode* x, int i, BTreeNode* y) {
    int j;
    BTreeNode* z = CreateNode(y->leaf);
    z->n = T - 1;

    for (j = 0; j < T - 1; j++) {
        z->keys[j] = y->keys[j + T];
    }

    if (!y->leaf) {
        for (j = 0; j < T; j++) {
            z->C[j] = y->C[j + T];
        }
    }

    y->n = T - 1;

    for (j = x->n; j >= i + 1; j--) {
        x->C[j + 1] = x->C[j];
    }
    x->C[i + 1] = z;

    for (j = x->n - 1; j >= i; j--) {
        x->keys[j + 1] = x->keys[j];
    }
    x->keys[i] = y->keys[T - 1];
    x->n = x->n + 1;
}

void InsertNonFull(BTreeNode* x, MayViTinh k) {
    int i = x->n - 1;

    if (x->leaf) {
        while (i >= 0 && x->keys[i].MaSo > k.MaSo) {
            x->keys[i + 1] = x->keys[i];
            i--;
        }
        x->keys[i + 1] = k;
        x->n = x->n + 1;
    } else {
        while (i >= 0 && x->keys[i].MaSo > k.MaSo) {
            i--;
        }
        if (x->C[i + 1]->n == 2 * T - 1) {
            SplitChild(x, i + 1, x->C[i + 1]);
            if (x->keys[i + 1].MaSo < k.MaSo) {
                i++;
            }
        }
        InsertNonFull(x->C[i + 1], k);
    }
}

void Insert(BTreeNode** root, MayViTinh k, bool HienThongBao) {
    if (Search(*root, k.MaSo) != NULL) {
        if (HienThongBao) {
            printf("Loi: Ma so may tinh %d da ton tai!\n", k.MaSo);
        }
        return;
    }

    if (*root == NULL) {
        *root = CreateNode(true);
        (*root)->keys[0] = k;
        (*root)->n = 1;
    } else {
        if ((*root)->n == 2 * T - 1) {
            int i = 0;
            BTreeNode* s = CreateNode(false);
            s->C[0] = *root;
            SplitChild(s, 0, *root);

            if (s->keys[0].MaSo < k.MaSo) {
                i++;
            }
            InsertNonFull(s->C[i], k);
            *root = s;
        } else {
            InsertNonFull(*root, k);
        }
    }

    if (HienThongBao) {
        printf("Da them may tinh ma so %d thanh cong!\n", k.MaSo);
    }
}

MayViTinh GetPred(BTreeNode* x, int idx) {
    BTreeNode* cur = x->C[idx];
    while (!cur->leaf) cur = cur->C[cur->n];
    return cur->keys[cur->n - 1];
}

MayViTinh GetSucc(BTreeNode* x, int idx) {
    BTreeNode* cur = x->C[idx + 1];
    while (!cur->leaf) cur = cur->C[0];
    return cur->keys[0];
}

void BorrowFromPrev(BTreeNode* x, int idx) {
    int i;
    BTreeNode* child = x->C[idx];
    BTreeNode* sibling = x->C[idx - 1];

    for (i = child->n - 1; i >= 0; --i)
        child->keys[i + 1] = child->keys[i];

    if (!child->leaf) {
        for (i = child->n; i >= 0; --i)
            child->C[i + 1] = child->C[i];
    }

    child->keys[0] = x->keys[idx - 1];
    if (!child->leaf)
        child->C[0] = sibling->C[sibling->n];

    x->keys[idx - 1] = sibling->keys[sibling->n - 1];
    child->n += 1;
    sibling->n -= 1;
}

void BorrowFromNext(BTreeNode* x, int idx) {
    int i;
    BTreeNode* child = x->C[idx];
    BTreeNode* sibling = x->C[idx + 1];

    child->keys[child->n] = x->keys[idx];
    if (!child->leaf)
        child->C[child->n + 1] = sibling->C[0];

    x->keys[idx] = sibling->keys[0];

    for (i = 1; i < sibling->n; ++i)
        sibling->keys[i - 1] = sibling->keys[i];

    if (!sibling->leaf) {
        for (i = 1; i <= sibling->n; ++i)
            sibling->C[i - 1] = sibling->C[i];
    }

    child->n += 1;
    sibling->n -= 1;
}

void Merge(BTreeNode* x, int idx) {
    int i;
    BTreeNode* child = x->C[idx];
    BTreeNode* sibling = x->C[idx + 1];

    child->keys[T - 1] = x->keys[idx];

    for (i = 0; i < sibling->n; ++i)
        child->keys[i + T] = sibling->keys[i];

    if (!child->leaf) {
        for (i = 0; i <= sibling->n; ++i)
            child->C[i + T] = sibling->C[i];
    }

    for (i = idx + 1; i < x->n; ++i)
        x->keys[i - 1] = x->keys[i];

    for (i = idx + 2; i <= x->n; ++i)
        x->C[i - 1] = x->C[i];

    child->n += sibling->n + 1;
    x->n--;
    free(sibling);
}

void Fill(BTreeNode* x, int idx) {
    if (idx != 0 && x->C[idx - 1]->n >= T)
        BorrowFromPrev(x, idx);
    else if (idx != x->n && x->C[idx + 1]->n >= T)
        BorrowFromNext(x, idx);
    else {
        if (idx != x->n) Merge(x, idx);
        else Merge(x, idx - 1);
    }
}

void RemoveFromLeaf(BTreeNode* x, int idx) {
    int i;
    for (i = idx + 1; i < x->n; ++i)
        x->keys[i - 1] = x->keys[i];
    x->n--;
}

void RemoveFromNonLeaf(BTreeNode* x, int idx) {
    int k = x->keys[idx].MaSo;
    if (x->C[idx]->n >= T) {
        MayViTinh pred = GetPred(x, idx);
        x->keys[idx] = pred;
        RemoveFromNode(x->C[idx], pred.MaSo);
    } else if (x->C[idx + 1]->n >= T) {
        MayViTinh succ = GetSucc(x, idx);
        x->keys[idx] = succ;
        RemoveFromNode(x->C[idx + 1], succ.MaSo);
    } else {
        Merge(x, idx);
        RemoveFromNode(x->C[idx], k);
    }
}

void RemoveFromNode(BTreeNode* x, int MaSo) {
    int idx = 0;
    while (idx < x->n && x->keys[idx].MaSo < MaSo)
        ++idx;

    if (idx < x->n && x->keys[idx].MaSo == MaSo) {
        if (x->leaf) RemoveFromLeaf(x, idx);
        else RemoveFromNonLeaf(x, idx);
    } else {
        bool flag;
        if (x->leaf) {
            printf("Khong tim thay may tinh co ma so %d de xoa!\n", MaSo);
            return;
        }
        flag = (idx == x->n);
        if (x->C[idx]->n < T)
            Fill(x, idx);

        if (flag && idx > x->n)
            RemoveFromNode(x->C[idx - 1], MaSo);
        else
            RemoveFromNode(x->C[idx], MaSo);
    }
}

void DeleteKey(BTreeNode** root, int MaSo) {
    if (*root == NULL) {
        printf("Cay rong!\n");
        return;
    }
    RemoveFromNode(*root, MaSo);
    if ((*root)->n == 0) {
        BTreeNode* tmp = *root;
        if ((*root)->leaf) *root = NULL;
        else *root = (*root)->C[0];
        free(tmp);
    }
}

void InThongTinMay(MayViTinh m) {
    printf("| %-8d | %-22s | %-10d | %-12d |\n",
           m.MaSo, m.TenCPU, m.DungLuongRAM, m.DungLuongOCung);
}

void InTieuDeBang(void) {
    printf("+----------+------------------------+------------+--------------+\n");
    printf("| Ma So    | Ten Bo Xu Ly (CPU)     | RAM (GB)   | O Cung (GB)  |\n");
    printf("+----------+------------------------+------------+--------------+\n");
}

void InChanBang(void) {
    printf("+----------+------------------------+------------+--------------+\n");
}

void LocTheoRAM(BTreeNode* root, int MinRAM) {
    int i;
    if (root == NULL) return;
    for (i = 0; i < root->n; i++) {
        if (!root->leaf) LocTheoRAM(root->C[i], MinRAM);
        if (root->keys[i].DungLuongRAM >= MinRAM) {
            InThongTinMay(root->keys[i]);
        }
    }
    if (!root->leaf) LocTheoRAM(root->C[i], MinRAM);
}

void LocTheoCPU(BTreeNode* root, const char* Keyword) {
    int i;
    if (root == NULL) return;
    for (i = 0; i < root->n; i++) {
        if (!root->leaf) LocTheoCPU(root->C[i], Keyword);
        if (strstr(root->keys[i].TenCPU, Keyword) != NULL) {
            InThongTinMay(root->keys[i]);
        }
    }
    if (!root->leaf) LocTheoCPU(root->C[i], Keyword);
}

void ThongKeDuLieu(BTreeNode* root, int* TongSoMay, long* TongRAM, MayViTinh* MaxHDD) {
    int i;
    if (root == NULL) return;
    for (i = 0; i < root->n; i++) {
        if (!root->leaf) ThongKeDuLieu(root->C[i], TongSoMay, TongRAM, MaxHDD);

        (*TongSoMay)++;
        (*TongRAM) += root->keys[i].DungLuongRAM;
        if (root->keys[i].DungLuongOCung > MaxHDD->DungLuongOCung) {
            *MaxHDD = root->keys[i];
        }
    }
    if (!root->leaf) ThongKeDuLieu(root->C[i], TongSoMay, TongRAM, MaxHDD);
}

MayViTinh NhapMayViTinh(void) {
    MayViTinh m;
    printf("Nhap ma so may tinh (so nguyen): ");
    scanf("%d", &m.MaSo);
    getchar();
    printf("Nhap ten bo xu ly (CPU): ");
    fgets(m.TenCPU, sizeof(m.TenCPU), stdin);
    m.TenCPU[strcspn(m.TenCPU, "\n")] = 0;
    printf("Nhap dung luong bo nho RAM (GB): ");
    scanf("%d", &m.DungLuongRAM);
    printf("Nhap dung luong dia cung (GB): ");
    scanf("%d", &m.DungLuongOCung);
    return m;
}

void TaoDuLieuMau(BTreeNode** root) {
    int i, n;
    MayViTinh ds[] = {
        {105, "Intel Core i5-12400F", 16, 512},
        {102, "AMD Ryzen 5 5600X", 16, 1024},
        {110, "Intel Core i7-13700K", 32, 2048},
        {101, "Intel Core i3-10105", 8, 256},
        {108, "Apple M2 Pro", 16, 512},
        {115, "AMD Ryzen 9 7950X", 64, 4096},
        {104, "Intel Core i5-11400", 8, 512}
    };
    n = sizeof(ds) / sizeof(ds[0]);
    for (i = 0; i < n; i++) {
        Insert(root, ds[i], false);
    }
}

int main(void) {
    BTreeNode* root = NULL;
    int Choice, MaSo, MinRAM;
    char Keyword[50];

    TaoDuLieuMau(&root);

    do {
        printf("\n================ QUAN LY MAY VI TINH ================\n");
        printf("1. Them may vi tinh moi\n");
        printf("2. Hien thi danh sach may vi tinh\n");
        printf("3. Tim kiem may vi tinh theo Ma so\n");
        printf("4. Xoa may vi tinh theo Ma so\n");
        printf("5. Trich loc may vi tinh theo dung luong RAM toi thieu\n");
        printf("6. Trich loc may vi tinh theo ten bo xu ly (CPU)\n");
        printf("7. Thong ke du lieu he thong\n");
        printf("0. Thoat chuong trinh\n");
        printf("==============================================================\n");
        printf("Nhap lua chon cua ban: ");
        scanf("%d", &Choice);

        switch (Choice) {
            case 1: {
                MayViTinh m = NhapMayViTinh();
                Insert(&root, m, true);
                break;
            }
            case 2: {
                if (root == NULL) {
                    printf("Danh sach trong!\n");
                } else {
                    InTieuDeBang();
                    Traverse(root);
                    InChanBang();
                }
                break;
            }
            case 3: {
                MayViTinh* kq;
                printf("Nhap ma so may tinh can tim: ");
                scanf("%d", &MaSo);
                kq = Search(root, MaSo);
                if (kq != NULL) {
                    printf("Tim thay may vi tinh:\n");
                    InTieuDeBang();
                    InThongTinMay(*kq);
                    InChanBang();
                } else {
                    printf("Khong tim thay may tinh co ma so %d.\n", MaSo);
                }
                break;
            }
            case 4: {
                printf("Nhap ma so may tinh can xoa: ");
                scanf("%d", &MaSo);
                if (Search(root, MaSo) != NULL) {
                    DeleteKey(&root, MaSo);
                    printf("Da xoa may tinh ma so %d thanh cong!\n", MaSo);
                } else {
                    printf("Khong tim thay may tinh ma so %d trong cay!\n", MaSo);
                }
                break;
            }
            case 5: {
                printf("Nhap dung luong RAM toi thieu (GB): ");
                scanf("%d", &MinRAM);
                printf("Danh sach may co RAM >= %d GB:\n", MinRAM);
                InTieuDeBang();
                LocTheoRAM(root, MinRAM);
                InChanBang();
                break;
            }
            case 6: {
                getchar();
                printf("Nhap ten CPU can tim (VD: Intel, Ryzen, i5): ");
                fgets(Keyword, sizeof(Keyword), stdin);
                Keyword[strcspn(Keyword, "\n")] = 0;
                printf("Ket qua trich loc theo CPU '%s':\n", Keyword);
                InTieuDeBang();
                LocTheoCPU(root, Keyword);
                InChanBang();
                break;
            }
            case 7: {
                if (root == NULL) {
                    printf("Cay rong, khong co du lieu thong ke!\n");
                } else {
                    int TongSoMay = 0;
                    long TongRAM = 0;
                    MayViTinh MaxHDD = {0, "", 0, -1};
                    ThongKeDuLieu(root, &TongSoMay, &TongRAM, &MaxHDD);

                    printf("\n--- BAO CAO THONG KE ---\n");
                    printf("- Tong so luong may vi tinh: %d may\n", TongSoMay);
                    printf("- Dung luong RAM trung binh: %.2f GB\n", (float)TongRAM / TongSoMay);
                    printf("- May co dung luong o cung lon nhat: Ma %d (%s - %d GB)\n",
                           MaxHDD.MaSo, MaxHDD.TenCPU, MaxHDD.DungLuongOCung);
                }
                break;
            }
            case 0: {
                printf("Ket thuc chuong trinh.\n");
                break;
            }
            default: {
                printf("Lua chon khong hop le!\n");
                break;
            }
        }
    } while (Choice != 0);

    return 0;
}