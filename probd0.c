// @stats: histogram of random numbers as a probability density, written to a file
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_SAMPLES 20  // Number of random samples
#define NUM_BINS 2        // Number of bins in the histogram
#define RANGE_MIN 0.0      // Minimum range of random values
#define RANGE_MAX 1.0      // Maximum range of random values

// Function to generate a random floating point number in [RANGE_MIN, RANGE_MAX]
double random_double()
{
    return RANGE_MIN + (RANGE_MAX - RANGE_MIN) * ((double) rand() / RAND_MAX);
}

int main()
{
    double samples[NUM_SAMPLES];
    int histogram[NUM_BINS] = {0};
    double bin_width = (RANGE_MAX - RANGE_MIN) / NUM_BINS;

    srand(time(NULL)); // Seed the random number generator

    // Generate random samples
    for (int i = 0; i < NUM_SAMPLES; i++) {
        samples[i] = random_double();
        int bin_index = (int) ((samples[i] - RANGE_MIN) / bin_width);
        if (bin_index >= NUM_BINS) bin_index = NUM_BINS - 1;
        histogram[bin_index]++;
    }

    // Write histogram data to a file
    FILE *file = fopen("histogram.dat", "w");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < NUM_BINS; i++) {
        double bin_center = RANGE_MIN + (i + 0.5) * bin_width;
        double probability_density = (double) histogram[i] / (NUM_SAMPLES * bin_width);
        fprintf(file, "%lf %lf\n", bin_center, probability_density);
    }

    fclose(file);
    printf("Histogram data saved to histogram.dat\n");
    printf("Use gnuplot or matplotlib to plot the data.\n");

    return 0;
}

