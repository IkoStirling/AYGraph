#include "AYTest.h"

#include <string>

int main() {
    ::printf("\n========================================\n");
    ::printf("   AYGraph Unit Test Suite\n");
    ::printf("========================================\n\n");
    return ayt::test::runAllTests("AYGraph");
}
