#include <stdio.h>
 
int main()
{
    int n,i;
    int at[20],bt[20],wt[20],tat[20],ct[20];
    float avg_wt=0,avg_tat=0;
 
    printf("Enter number of processes: ");
    scanf("%d",&n);
 
    for(i=0;i<n;i++)
    {
        printf("\nEnter Arrival Time of P%d: ",i+1);
        scanf("%d",&at[i]);
 
        printf("Enter Burst Time of P%d: ",i+1);
        scanf("%d",&bt[i]);
    }
 
    ct[0]=at[0]+bt[0];
    tat[0]=ct[0]-at[0];
    wt[0]=tat[0]-bt[0];
 
    for(i=1;i<n;i++)
    {
        if(ct[i-1] < at[i])
            ct[i]=at[i]+bt[i];
        else
            ct[i]=ct[i-1]+bt[i];
 
        tat[i]=ct[i]-at[i];
        wt[i]=tat[i]-bt[i];
    }
 
    printf("\nProcess\tAT\tBT\tWT\tTAT\n");
 
    for(i=0;i<n;i++)
    {
        avg_wt+=wt[i];
        avg_tat+=tat[i];
 
        printf("P%d\t%d\t%d\t%d\t%d\n",i+1,at[i],bt[i],wt[i],tat[i]);
    }
 
    avg_wt/=n;
    avg_tat/=n;
 
    printf("\nAverage Waiting Time = %.2f",avg_wt);
    printf("\nAverage Turnaround Time = %.2f\n",avg_tat);
 
    return 0;
}