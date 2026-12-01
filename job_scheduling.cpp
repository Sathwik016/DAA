#include <algorithm>
#include <iostream>
#include <vector>

struct Job {
    int id;
    int deadline;
    long long profit;
};

int main() {
    int jobCount;
    std::cout << "Enter the number of jobs: ";
    if (!(std::cin >> jobCount) || jobCount < 0) {
        std::cerr << "Invalid job count.\n";
        return 1;
    }

    std::vector<Job> jobs(jobCount);
    std::cout << "Enter each job's deadline and profit:\n";
    for (int index = 0; index < jobCount; ++index) {
        jobs[index].id = index + 1;
        if (!(std::cin >> jobs[index].deadline >> jobs[index].profit) ||
            jobs[index].deadline < 0) {
            std::cerr << "Deadlines must be non-negative and all inputs must be valid.\n";
            return 1;
        }
    }

    std::sort(jobs.begin(), jobs.end(), [](const Job& left, const Job& right) {
        return left.profit > right.profit;
    });

    const int slotCount = std::min(jobCount, [&jobs]() {
        int maximumDeadline = 0;
        for (const Job& job : jobs) {
            maximumDeadline = std::max(maximumDeadline, job.deadline);
        }
        return maximumDeadline;
    }());
    std::vector<int> schedule(slotCount, -1);
    long long totalProfit = 0;

    for (const Job& job : jobs) {
        if (job.profit <= 0) {
            continue;
        }
        const int latestSlot = std::min(job.deadline, slotCount) - 1;
        for (int slot = latestSlot; slot >= 0; --slot) {
            if (schedule[slot] == -1) {
                schedule[slot] = job.id;
                totalProfit += job.profit;
                break;
            }
        }
    }

    std::cout << "Scheduled jobs by time slot:\n";
    for (int slot = 0; slot < slotCount; ++slot) {
        if (schedule[slot] == -1) {
            std::cout << "Slot " << slot + 1 << ": idle\n";
        } else {
            std::cout << "Slot " << slot + 1 << ": Job " << schedule[slot] << '\n';
        }
    }
    std::cout << "Maximum profit: " << totalProfit << '\n';
    return 0;
}