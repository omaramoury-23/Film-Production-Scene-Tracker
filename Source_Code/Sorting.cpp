
#include "Sorting.h"

void Sorting::bubbleSortByDuration(
    Scene* scenes[],
    std::size_t count
) {
    if (scenes == nullptr || count < 2) {
        return;
    }

    for (std::size_t i = 0; i < count - 1; i++) {
        for (std::size_t j = 0; j < count - i - 1; j++) {

            if (scenes[j] == nullptr ||
                scenes[j + 1] == nullptr) {
                continue;
            }

            if (scenes[j]->duration >
                scenes[j + 1]->duration) {

                Scene* temp = scenes[j];
                scenes[j] = scenes[j + 1];
                scenes[j + 1] = temp;
            }
        }
    }
}

