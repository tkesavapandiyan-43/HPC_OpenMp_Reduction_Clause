#include <stdio.h>
#include <omp.h>

double f(double x) {
    return x * x;
}

int main() {
    int n, n_threads,i;
    double a, b;

    printf("Enter no of trapezoids: ");
    scanf("%d", &n);
    printf("Enter a and b: ");
    scanf("%lf %lf", &a, &b);
    printf("Enter no of threads: ");
    scanf("%d", &n_threads);

    double h = (b - a) / n;
    double global_sum = 0.0;

    #pragma omp parallel num_threads(n_threads)
    {
        double local_sum = 0.0;
        int thread_id = omp_get_thread_num();

        #pragma omp for
        for (i = 1; i < n; i++) {
            local_sum += f(a + i * h);
        }

        printf("Thread %d local sum: %f\n", thread_id, local_sum);

        #pragma omp atomic
        global_sum += local_sum;
    }

    double integral = h * ((f(a) + f(b)) / 2.0 + global_sum);
    printf("\nFinal Global Sum (sum of locals): %f\n", global_sum);
    printf("Integral = %f\n", integral);

    return 0;
}
