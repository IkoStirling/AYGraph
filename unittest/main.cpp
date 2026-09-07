#include "AYTest.h"

#include <AYAudio/AudioComponents.h>
#include <AYEntity/EntityModule.h>

#include <string>

int main(int argc, char* argv[]) {
    ayt::entity::registerEntityComponents();
    ayt::audio::registerAudioComponents();

    ::printf("\n========================================\n");
    ::printf("   AYGraph Unit Test Suite\n");
    ::printf("========================================\n\n");
    if (argc > 1) {
        return ayt::test::runSuite(argv[1]);
    }
    return ayt::test::runAllTests("AYGraph");
}
