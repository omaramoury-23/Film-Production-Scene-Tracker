
#include "Statistics.h"
#include <iostream>
#include <iomanip>

ProductionStats Statistics::calculate(
    Scene* const scenes[],
    std::size_t count
) {
    ProductionStats stats;

    if (scenes == nullptr) {
        return stats;
    }

    for (std::size_t i = 0; i < count; i++) {
        if (scenes[i] == nullptr) {
            continue;
        }

        stats.total++;

        switch (scenes[i]->status) {
            case SceneStatus::Pending:
                stats.pending++;
                break;

            case SceneStatus::Scheduled:
                stats.scheduled++;
                break;

            case SceneStatus::Filmed:
                stats.filmed++;
                break;
        }
    }

    if (stats.total > 0) {
        stats.completionPercentage =
            (static_cast<double>(stats.filmed) /
             stats.total) * 100.0;
    }

    return stats;
}

void Statistics::displayStatistics(
    const ProductionStats& stats
) {
    std::cout << "\n===== Production Statistics =====\n";

    std::cout << "Total Scenes: " << stats.total << '\n';
    std::cout << "Pending Scenes: " << stats.pending << '\n';
    std::cout << "Scheduled Scenes: " << stats.scheduled << '\n';
    std::cout << "Filmed Scenes: " << stats.filmed << '\n';

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Completion Percentage: "
              << stats.completionPercentage << "%\n";

    std::cout << "=================================\n";
}

