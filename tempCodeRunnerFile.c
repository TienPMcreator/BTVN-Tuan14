#include <stdio.h>
#include <stdlib.h>

struct NodeAVL {
    int giaTri;
    struct NodeAVL *conTrai;
    struct NodeAVL *conPhai;
    int chieuCao;
};

typedef struct NodeAVL NodeAVL;

// Tạo nút mới
NodeAVL* taoNut(int x) {
    NodeAVL *nut = (NodeAVL*)malloc(sizeof(NodeAVL));
    nut->giaTri = x;
    nut->conTrai = NULL;
    nut->conPhai = NULL;
    nut->chieuCao = 0;
    return nut;
}

// Lấy chiều cao
int layChieuCao(NodeAVL *nut) {
    return (nut == NULL) ? -1 : nut->chieuCao;
}

// Tìm max
int timMax(int a, int b) {
    return (a > b) ? a : b;
}

// Độ lệch cân bằng
int doLech(NodeAVL *nut) {
    if (nut == NULL)
        return 0;

    return layChieuCao(nut->conTrai) - layChieuCao(nut->conPhai);
}

// Xoay phải (LL)
void xoayPhai(NodeAVL **nutMatCanBang) {
    NodeAVL *nutConTrai = (*nutMatCanBang)->conTrai;

    (*nutMatCanBang)->conTrai = nutConTrai->conPhai;
    nutConTrai->conPhai = *nutMatCanBang;

    (*nutMatCanBang)->chieuCao =
        timMax(layChieuCao((*nutMatCanBang)->conTrai),
               layChieuCao((*nutMatCanBang)->conPhai)) + 1;

    nutConTrai->chieuCao =
        timMax(layChieuCao(nutConTrai->conTrai),
               layChieuCao(nutConTrai->conPhai)) + 1;

    *nutMatCanBang = nutConTrai;
}

// Xoay trái (RR)
void xoayTrai(NodeAVL **nutMatCanBang) {
    NodeAVL *nutConPhai = (*nutMatCanBang)->conPhai;

    (*nutMatCanBang)->conPhai = nutConPhai->conTrai;
    nutConPhai->conTrai = *nutMatCanBang;

    (*nutMatCanBang)->chieuCao =
        timMax(layChieuCao((*nutMatCanBang)->conTrai),
               layChieuCao((*nutMatCanBang)->conPhai)) + 1;

    nutConPhai->chieuCao =
        timMax(layChieuCao(nutConPhai->conTrai),
               layChieuCao(nutConPhai->conPhai)) + 1;

    *nutMatCanBang = nutConPhai;
}

// Xoay kép LR
void xoayKepTraiPhai(NodeAVL **nutGoc) {
    xoayTrai(&((*nutGoc)->conTrai));
    xoayPhai(nutGoc);
}

// Xoay kép RL
void xoayKepPhaiTrai(NodeAVL **nutGoc) {
    xoayPhai(&((*nutGoc)->conPhai));
    xoayTrai(nutGoc);
}

// Chèn AVL
void chenAVL(int giaTriMoi, NodeAVL **goc) {
    if (*goc == NULL) {
        *goc = taoNut(giaTriMoi);
        return;
    }

    if (giaTriMoi < (*goc)->giaTri) {

        chenAVL(giaTriMoi, &((*goc)->conTrai));

        if (doLech(*goc) == 2) {
            if (giaTriMoi < (*goc)->conTrai->giaTri)
                xoayPhai(goc);
            else
                xoayKepTraiPhai(goc);
        }
    }
    else if (giaTriMoi > (*goc)->giaTri) {

        chenAVL(giaTriMoi, &((*goc)->conPhai));

        if (doLech(*goc) == -2) {
            if (giaTriMoi > (*goc)->conPhai->giaTri)
                xoayTrai(goc);
            else
                xoayKepPhaiTrai(goc);
        }
    }
    else {
        return;
    }

    (*goc)->chieuCao =
        timMax(layChieuCao((*goc)->conTrai),
               layChieuCao((*goc)->conPhai)) + 1;
}

// Duyệt trước
void duyetTruoc(NodeAVL *goc) {
    if (goc != NULL) {
        printf("%d ", goc->giaTri);
        duyetTruoc(goc->conTrai);
        duyetTruoc(goc->conPhai);
    }
}

// Duyệt giữa
void duyetGiua(NodeAVL *goc) {
    if (goc != NULL) {
        duyetGiua(goc->conTrai);
        printf("%d ", goc->giaTri);
        duyetGiua(goc->conPhai);
    }
}

// Duyệt sau
void duyetSau(NodeAVL *goc) {
    if (goc != NULL) {
        duyetSau(goc->conTrai);
        duyetSau(goc->conPhai);
        printf("%d ", goc->giaTri);
    }
}

int main() {
    NodeAVL *goc = NULL;

    int daySo[] = {32, 51, 27, 83, 96, 11, 45, 75, 66};
    int soLuong = sizeof(daySo) / sizeof(daySo[0]);

    for (int i = 0; i < soLuong; i++) {
        chenAVL(daySo[i], &goc);
    }

    printf("Duyet truoc: ");
    duyetTruoc(goc);

    printf("\nDuyet giua: ");
    duyetGiua(goc);

    printf("\nDuyet sau: ");
    duyetSau(goc);

    printf("\n");

    return 0;
}