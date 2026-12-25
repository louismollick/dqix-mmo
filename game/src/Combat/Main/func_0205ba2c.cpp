#include <globaldefs.h>

struct Struct_0205ba2c {
    int itemCount_0_;
    int pageCount_4_;
    int columnCount_8_;
    int rowCount_c_;
    unsigned char isRowMajor_10_;
    int page_14_;
    int column_18_;
    int row_1c_;
    int pMajorCount_20_;
    int pMinorCount_24_;
    int pMajorIndex_28_;
    int pMinorIndex_2c_;
};

// USA: InitMenuCursor_0205ba2c
extern "C" ARM void InitMenuCursor_0205ba2c(struct Struct_0205ba2c* cursor) {
    cursor->itemCount_0_ = 0;
    cursor->pageCount_4_ = 1;
    cursor->columnCount_8_ = 1;
    cursor->rowCount_c_ = 1;
    cursor->isRowMajor_10_ = 0;
    cursor->page_14_ = 0;
    cursor->column_18_ = 0;
    cursor->row_1c_ = 0;
    cursor->pMajorCount_20_ = 0;
    cursor->pMinorCount_24_ = 0;
    cursor->pMajorIndex_28_ = 0;
    cursor->pMinorIndex_2c_ = 0;
}
