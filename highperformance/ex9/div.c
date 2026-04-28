#include<stdio.h>
int main(){
   int n,k,i,ls=0;
   printf("Enter the no of array elements : ");
   scanf("%d",&n);
   int arr[n];
   for(i=0;i<n;i++)
      scanf("%d",&arr[i]);
   printf("Enter the value of \'K\': ");
   scanf("%d",&k);
#pragma omp parallel for reduction(+:ls)
   for(i=0;i<n;i++){
      if(arr[i]%k==0)
	 ls+=arr[i];
   }
   printf("Sum of numbers divisible by \"%d\" : %d",k,ls);
}
