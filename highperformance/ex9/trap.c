#include <stdio.h>
#include <omp.h>

// The function we are integrating (e.g., f(x) = x^2)
double f(double x) {
    return x * x;
}

int main() {
    double a,b;
    int i,n;
    printf("Enter a,b,n:");
    scanf("%lf %lf %d",&a,&b,&n);
    double h = (b - a) / n;
    double total_area;
    total_area = (f(a) + f(b)) / 2.0;
    printf("For region 0 area is %lf\n",total_area);
    #pragma omp parallel for reduction(+:total_area)
    for (i = 1; i < n; i++) {
        total_area += f(a + i * h);
	printf("For region %d area is %lf\n",i,f(a+i*h));
    }
    total_area = total_area * h;
    printf("Estimated Area: %f\n", total_area);
    return 0;
}
