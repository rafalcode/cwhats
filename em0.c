// @stats: expectation-maximisation for a two-component Gaussian mixture
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// #define MAX_ITER 100
#define MAX_ITER 2
#define EPSILON 1e-6

// Gaussian probability density function
double gaussian(double x, double mean, double variance)
{
    return (1.0 / sqrt(2.0 * M_PI * variance)) * exp(-0.5 * (x - mean) * (x - mean) / variance);
}

// EM algorithm for Gaussian Mixture Model (GMM)
void em_gmm(double *data, int n, double *mean, double *variance, double *mixing_coeff)
{
    double *gamma = (double *)malloc(n * sizeof(double)); // Responsibility matrix
    double new_mean[2], new_variance[2], new_mixing_coeff[2];

    for (int iter = 0; iter < MAX_ITER; iter++) {
        // E-Step: Compute responsibilities
        for (int i = 0; i < n; i++) {
            double p1 = mixing_coeff[0] * gaussian(data[i], mean[0], variance[0]);
            double p2 = mixing_coeff[1] * gaussian(data[i], mean[1], variance[1]);
            gamma[i] = p1 / (p1 + p2);
            printf("estep %i / gamma = %4.4f\n", i, gamma[i]); 
        }

        // M-Step: Update parameters
        double sum_gamma1 = 0, sum_gamma2 = 0;
        double sum_gamma1_x = 0, sum_gamma2_x = 0;
        double sum_gamma1_x2 = 0, sum_gamma2_x2 = 0;

        for (int i = 0; i < n; i++) {
            sum_gamma1 += gamma[i];
            sum_gamma2 += (1 - gamma[i]);

            sum_gamma1_x += gamma[i] * data[i];
            sum_gamma2_x += (1 - gamma[i]) * data[i];

            sum_gamma1_x2 += gamma[i] * data[i] * data[i];
            sum_gamma2_x2 += (1 - gamma[i]) * data[i] * data[i];
        }

        new_mean[0] = sum_gamma1_x / sum_gamma1;
        new_mean[1] = sum_gamma2_x / sum_gamma2;

        new_variance[0] = (sum_gamma1_x2 / sum_gamma1) - (new_mean[0] * new_mean[0]);
        new_variance[1] = (sum_gamma2_x2 / sum_gamma2) - (new_mean[1] * new_mean[1]);

        new_mixing_coeff[0] = sum_gamma1 / n;
        new_mixing_coeff[1] = sum_gamma2 / n;

        // Convergence check
        if (fabs(new_mean[0] - mean[0]) < EPSILON && fabs(new_mean[1] - mean[1]) < EPSILON &&
            fabs(new_variance[0] - variance[0]) < EPSILON && fabs(new_variance[1] - variance[1]) < EPSILON)
            break;

        // Update parameters
        mean[0] = new_mean[0];
        mean[1] = new_mean[1];
        variance[0] = new_variance[0];
        variance[1] = new_variance[1];
        mixing_coeff[0] = new_mixing_coeff[0];
        mixing_coeff[1] = new_mixing_coeff[1];
    }

    free(gamma);
}

int main()
{
    // Sample dataset
    double data[] = {1.0, 1.2, 0.8, 5.0, 5.2, 4.8, 3.0, 3.2, 2.8};
    int n = sizeof(data) / sizeof(data[0]);

    // Initial guesses
    double mean[2] = {1.0, 5.0};
    double variance[2] = {1.0, 1.0};
    double mixing_coeff[2] = {0.5, 0.5};

    // Run EM algorithm
    em_gmm(data, n, mean, variance, mixing_coeff);

    // Output results
    printf("Estimated Parameters:\n");
    printf("Mean 1: %f, Variance 1: %f, Mixing Coefficient 1: %f\n", mean[0], variance[0], mixing_coeff[0]);
    printf("Mean 2: %f, Variance 2: %f, Mixing Coefficient 2: %f\n", mean[1], variance[1], mixing_coeff[1]);

    return 0;
}
