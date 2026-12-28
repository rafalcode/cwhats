// @time: weekday and epoch time of a hard-coded date with mktime and strftime
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    struct tm *tm0 = calloc(1, sizeof(struct tm)); // Ensure all fields start as zero

    char *somedate="15022024";
    int dd, mm, yyyy;
    sscanf(somedate, "%2d%2d%4d", &dd, &mm, &yyyy);

    tm0->tm_year = yyyy - 1900; // Year since 1900
    tm0->tm_mon = mm - 1;        // February (0-based)
    tm0->tm_mday = dd;          // Day of the month

    printf("Before mktime: tm_wday = %d\n", tm0->tm_wday); // Should be 0 or garbage

    time_t epoch_time = mktime(tm0);  // Normalize and fill in fields

    if (epoch_time == -1) {
        printf("mktime failed!\n");
    } else {
        printf("After mktime: tm_wday = %d\n", tm0->tm_wday);
        printf("Epoch time: %ld\n", epoch_time);

        char buffer[50];
        strftime(buffer, sizeof(buffer), "%A", tm0);
        printf("Formatted weekday: %s\n", buffer);
    }
    free(tm0);

    return 0;
}
