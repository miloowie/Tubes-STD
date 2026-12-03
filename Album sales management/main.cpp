#include <iostream>
#include "MLL.h"
using namespace std;

int main() {
    ListParent L;
    createListParent(L);

    isiDataDummy(L);
    printAll(L);

    return 0;
}
