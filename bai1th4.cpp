#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
    char hoten[30];
    int masv;
    float d1, d2, d3;
} Data;
typedef struct tagNode {
    Data infor;
    struct tagNode *next, *prev;
} Node;

typedef struct {
    Node* pHead;
    Node* pTail;
    int spt;
} DList;
void initList(DList* L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}

int emptyList(DList L) {
    return (L.spt == 0);
}
Node* createNode(Data x) {
    Node* pp = (Node*)malloc(sizeof(Node));
    if (pp != NULL) {
        pp->infor = x;
        pp->next = NULL;
        pp->prev = NULL;
    }
    return pp;
}
void insert_Head(DList* L, Data x) {
    Node* pp = createNode(x);
    if (pp == NULL) return;

    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        L->pHead->prev = pp;
        pp->next = L->pHead;
        L->pHead = pp;
    }
    L->spt++;
}
void insert_Tail(DList* L, Data x) {
    Node* pp = createNode(x);
    if (pp == NULL) return;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        L->pTail->next = pp;
        pp->prev = L->pTail;
        L->pTail = pp;
    }
    L->spt++;
}
Node* searchNode(DList L, int masv) {
    Node* p = L.pHead;
    while (p != NULL) {
        if (p->infor.masv == masv) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}
void in(Data x) {
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",
           x.hoten, x.masv, x.d1, x.d2, x.d3);
}
void searchByName(DList L, char K[30]) {
    if (emptyList(L)) {
        printf("Danh sach dang rong!\n");
        return;
    }
    Node* p = L.pHead;
    int dem = 0;
    while (p != NULL) {
        if (strstr(p->infor.hoten, K) != NULL) {
            in(p->infor);
            dem++;
        }
        p = p->next;
    }
    if (dem == 0) {
        printf("Khong tim thay sinh vien nao co ten chua '%s'!\n", K);
    } else {
        printf("-> Tim thay tong cong %d sinh vien.\n", dem);
    }
}
void insert_After(DList* L, Node* q, Data x) {
    if (q == NULL) return;
    Node* pp = createNode(x);
    if (pp == NULL) return;
    pp->next = q->next;
    pp->prev = q;
    if (q->next != NULL) {
        q->next->prev = pp;
    } else {
        L->pTail = pp;
    }
    q->next = pp;
    L->spt++;
}
void insert_Before(DList* L, Node* q, Data x) {
    if (q == NULL) return;
    Node* pp = createNode(x);
    if (pp == NULL) return;
    pp->prev = q->prev;
    pp->next = q;
    q->prev = pp;
    if (q == L->pHead) {
        L->pHead = pp;
    } else {
        pp->prev->next = pp;
    }
    L->spt++;
}
void del_Head(DList *L) {
    Node *pp;
    if (emptyList(*L)) return;
    else {
        pp = L->pHead;
        L->pHead = pp->next;
        if (L->pHead != NULL) L->pHead->prev = NULL;
        free(pp);
        L->spt--;
        if (L->pHead == NULL) L->pTail = NULL;
    } 
}
void del_After(DList *L, Node *q) {
    Node *pp;
    if (NULL == q || NULL == q->next) return;
    else {
        pp = q->next;
        q->next = pp->next;
        if (pp->next != NULL) pp->next->prev = q;
        if (NULL == L->pTail || pp == L->pTail)
            L->pTail = q;
        free(pp);
        L->spt--;
    }
}
void del_K(DList *L, char K[30]) {
    Node *pp = L->pHead, *q;
    while (pp != NULL && !strstr(pp->infor.hoten, K)) {
        pp = pp->next; 
    }
    if (NULL == pp) {
        printf("Khong tim thay sinh vien co ten chua '%s' de xoa!\n", K);
        return;
    } else {
        if (pp == L->pHead) del_Head(L);
        else {
            q = pp->prev;
            del_After(L, q);
        }
        printf("Da xoa thanh cong!\n");
    }
}
void swapData(Data *a, Data *b) {
    Data temp = *a;
    *a = *b;
    *b = temp;
}
void sortByMasv(DList *L) {
    if (emptyList(*L) || L->pHead->next == NULL) return;
    for (Node *p = L->pHead; p->next != NULL; p = p->next) {
        for (Node *q = p->next; q != NULL; q = q->next) {
            if (p->infor.masv > q->infor.masv) {
                swapData(&(p->infor), &(q->infor));
            }
        }
    }
    printf("Da sap xep danh sach tang dan theo ma sinh vien!\n");
}
void sortByDiem(DList *L) {
    if (emptyList(*L) || L->pHead->next == NULL) return;
    for (Node *p = L->pHead; p->next != NULL; p = p->next) {
        for (Node *q = p->next; q != NULL; q = q->next) {
            float dtbP = (p->infor.d1 + p->infor.d2 + p->infor.d3) / 3.0;
            float dtbQ = (q->infor.d1 + q->infor.d2 + q->infor.d3) / 3.0;
            if (dtbP < dtbQ) {
                swapData(&(p->infor), &(q->infor));
            }
        }
    }
    printf("Da sap xep danh sach giam dan theo diem trung binh!\n");
}
void nhap(Data* x) {
    printf("Nhap ma sinh vien: ");
    scanf("%d", &(x->masv));
    if (x->masv > 0) {
        printf("Nhap ho ten sinh vien: ");
        scanf(" %[^\n]", x->hoten);
        printf("Nhap diem mon 1: ");
        scanf("%f", &(x->d1));
        printf("Nhap diem mon 2: ");
        scanf("%f", &(x->d2));
        printf("Nhap diem mon 3: ");
        scanf("%f", &(x->d3));
    }
}
void processList(DList DL) {
    if (emptyList(DL)) {
        printf("Danh sach dang rong!\n");
        return;
    }
    Node* pp = DL.pHead;
    while (pp != NULL) {
        in(pp->infor);
        pp = pp->next;
    }
}
void processListReverse(DList DL) {
    if (emptyList(DL)) {
        printf("Danh sach dang rong!\n");
        return;
    }
    Node* pp = DL.pTail;
    while (pp != NULL) {
        in(pp->infor);
        pp = pp->prev;
    }
}
void freeList(DList* L) {
    Node* p;
    while (L->pHead != NULL) {
        p = L->pHead;
        L->pHead = L->pHead->next;
        free(p);
    }
    L->pTail = NULL;
    L->spt = 0;
}
int main() {
    DList L;
    int kt = 0, chon, maTim;
    char tenTim[30];
    Data x;
    Node* q;
    initList(&L);
    do {
        printf("\n=== CHUONG TRINH LAM VIEC VOI DSLK KEP SV ===\n");
        printf("1: Them nut vao dau danh sach\n");
        printf("2: Them nut vao cuoi danh sach\n");
        printf("3: Them nut vao sau mot nut khac trong danh sach\n");
        printf("4: Them nut vao truoc mot nut khac trong danh sach\n");
        printf("5: Xoa theo ten\n");
        printf("6: Tim kiem sinh vien theo ma so\n");
        printf("7: Tim kiem sinh vien theo ten\n");
        printf("8: Duyet danh sach (Tu cuoi ve dau)\n");
        printf("9: Duyet danh sach (Tu dau den cuoi)\n");
        printf("10: Sap xep theo ma sinh vien (Tang dan)\n");
        printf("11: Sap xep theo diem trung binh (Giam dan)\n");
        printf("0: Thoat\n");
        printf("Moi ban chon: ");
        scanf("%d", &chon);
        switch (chon) {
            case 1:
                printf("\n--- Them dau danh sach ---\n");
                nhap(&x);
                if (x.masv > 0) insert_Head(&L, x);
                break;
            case 2:
                printf("\n--- Them cuoi danh sach ---\n");
                nhap(&x);
                if (x.masv > 0) insert_Tail(&L, x);
                break;
            case 3:
                printf("\n--- Them sau mot sinh vien ---\n");
                printf("Nhap ma sinh vien dung truoc: ");
                scanf("%d", &maTim);
                q = searchNode(L, maTim);
                if (q != NULL) {
                    printf("Da tim thay SV! Nhap thong tin SV moi can chen:\n");
                    nhap(&x);
                    if (x.masv > 0) insert_After(&L, q, x);
                } else {
                    printf("Khong tim thay sinh vien co ma %d!\n", maTim);
                }
                break;
            case 4:
                printf("\n--- Them truoc mot sinh vien ---\n");
                printf("Nhap ma sinh vien dung sau: ");
                scanf("%d", &maTim);
                q = searchNode(L, maTim);
                if (q != NULL) {
                    printf("Da tim thay SV! Nhap thong tin SV moi can chen:\n");
                    nhap(&x);
                    if (x.masv > 0) insert_Before(&L, q, x);
                } else {
                    printf("Khong tim thay sinh vien co ma %d!\n", maTim);
                }
                break;
            case 5:
                printf("\n--- Xoa sinh vien theo ten ---\n");
                printf("Nhap ten sinh vien can xoa: ");
                scanf(" %[^\n]", tenTim);
                del_K(&L, tenTim);
                break;
            case 6:
                printf("\n--- Tim kiem sinh vien theo ma so ---\n");
                printf("Nhap ma sinh vien can tim: ");
                scanf("%d", &maTim);
                q = searchNode(L, maTim);
                if (q != NULL) {
                    printf("Da tim thay sinh vien:\n");
                    in(q->infor);
                } else {
                    printf("Khong tim thay sinh vien co ma %d!\n", maTim);
                }
                break;
            case 7:
                printf("\n--- Tim kiem sinh vien theo ten ---\n");
                printf("Nhap ten (hoac mot phan ten) can tim: ");
                scanf(" %[^\n]", tenTim);
                searchByName(L, tenTim);
                break;
            case 8:
                printf("\n--- Danh sach sinh vien duyet nguoc (Tong: %d) ---\n", L.spt);
                processListReverse(L);
                break;
            case 9:
                printf("\n--- Danh sach sinh vien duyet xuoi (Tong: %d) ---\n", L.spt);
                processList(L);
                break;
            case 10:
                printf("\n--- Sap xep theo ma sinh vien ---\n");
                sortByMasv(&L);
                processList(L);
                break;
            case 11:
                printf("\n--- Sap xep theo diem trung binh ---\n");
                sortByDiem(&L);
                processList(L);
                break;
            case 0:
                freeList(&L);
                printf("Bye bye!\n");
                kt = 1;
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (kt == 0);
    return 0;
}
