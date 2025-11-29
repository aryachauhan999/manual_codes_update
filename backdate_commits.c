#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    struct tm date = {0};

    // Start: 01 Oct 2025
    date.tm_year = 2025 - 1900;
    date.tm_mon  = 9;    // October (0 = Jan, so 9 = Oct)
    date.tm_mday = 1;

    time_t end;
    struct tm end_date = {0};

    // End: 29 Nov 2025 (today)
    end_date.tm_year = 2025 - 1900;
    end_date.tm_mon  = 10; // November
    end_date.tm_mday = 29;

    end = mktime(&end_date);

    printf("Generating human-like commits from 01 Oct 2025 to 29 Nov 2025...\n\n");

    srand(time(NULL)); // random seed

    while (mktime(&date) <= end) {

        // Decide how many commits today (with some off days)
        // ~25% days -> 0 commits
        // ~50% days -> 1-2 commits
        // ~25% days -> 3-4 commits
        int roll = rand() % 100;
        int commits_today = 0;

        if (roll < 25) {
            commits_today = 0;               // off day
        } else if (roll < 75) {
            commits_today = 1 + rand() % 2;  // 1–2 commits
        } else {
            commits_today = 3 + rand() % 2;  // 3–4 commits
        }

        char date_str[100];
        strftime(date_str, sizeof(date_str), "%Y-%m-%d", &date);

        printf("%s -> %d commits\n", date_str, commits_today);

        // If today is an off day, skip commit loop
        if (commits_today == 0) {
            date.tm_mday++;
            mktime(&date);
            continue;
        }

        for (int i = 0; i < commits_today; i++) {

            // randomize hour, minute, second
            int hour = rand() % 24;
            int min  = rand() % 60;
            int sec  = rand() % 60;

            struct tm commit_time = date;
            commit_time.tm_hour = hour;
            commit_time.tm_min  = min;
            commit_time.tm_sec  = sec;

            char timestamp[100];
            strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", &commit_time);

            // Append something to log.txt
            FILE *f = fopen("log.txt", "a");
            if (f == NULL) {
                perror("Failed to open log.txt");
                return 1;
            }
            fprintf(f, "Commit made at %s\n", timestamp);
            fclose(f);

            // Build and run git command
            char command[400];
            sprintf(command,
                    "git add log.txt && "
                    "GIT_AUTHOR_DATE=\"%s\" GIT_COMMITTER_DATE=\"%s\" "
                    "git commit -m \"Commit on %s\" --quiet",
                    timestamp, timestamp, timestamp);

            system(command);
        }

        // Move to next day
        date.tm_mday++;
        mktime(&date);
    }

    printf("\nDone! Now add remote (if not added) and push:\n");
    printf("  git remote add origin <your-repo-url>\n");
    printf("  git branch -M main\n");
    printf("  git push -u origin main --force\n");

    return 0;
}
