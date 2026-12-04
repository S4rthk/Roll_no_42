#include <stdio.h>
#include <stdlib.h>
#define N 20
#define P 10
#define S 100

float data[S][N];
int label[S];

int count(int c[]) {
    int n=0;
    for(int i=0;i<N;i++) n+=c[i];
    return n;
}

float accuracy(int c[],int start,int end) {
    int correct=0;
    if(count(c)==0) return 0;

    for(int i=start;i<end;i++) {
        float min=1000;
        int pred=0;
        for(int j=0;j<60;j++) {
            float d=0;
            for(int k=0;k<N;k++) {
                float x=data[i][k]-data[j][k];
                d+=c[k]*x*x;
            }
            if(d<min) {
                min=d;
                pred=label[j];
            }
        }
        correct+=(pred==label[i]);
    }
    return 100.0*correct/(end-start);
}

float fitness(int c[]) {
    return accuracy(c,60,80)-0.5*count(c);
}

int main() {
    int pop[P][N],child[N],all[N],b,w;

    // Generate dataset
    for(int i=0;i<S;i++) {
        for(int j=0;j<N;j++)
            data[i][j]=(float)rand()/RAND_MAX;
        label[i]=data[i][0]+data[i][1]+data[i][2]>1.5;
    }

    // Initialize population
    for(int i=0;i<P;i++)
        for(int j=0;j<N;j++) pop[i][j]=rand()%2;

    for(int g=0;g<=100;g++) {
        b=w=0;

        // Selection
        for(int i=0;i<P;i++) {
            if(fitness(pop[i])>fitness(pop[b])) b=i;
            if(fitness(pop[i])<fitness(pop[w])) w=i;
        }
        if(g==100) break;

        // Crossover
        int p=rand()%P,point=rand()%N;
        for(int i=0;i<N;i++)
            child[i]=i<point?pop[b][i]:pop[p][i];

        // Mutation
        int m=rand()%N;
        child[m]=1-child[m];

        if(fitness(child)>fitness(pop[w]))
            for(int i=0;i<N;i++) pop[w][i]=child[i];
    }

    printf("Optimal Chromosome: ");
    for(int i=0;i<N;i++) {
        printf("%d",pop[b][i]);
        all[i]=1;
    }

    printf("\nSelected Features: ");
    for(int i=0;i<N;i++)
        if(pop[b][i]) printf("F%d ",i+1);

    printf("\nFeature Count: %d",count(pop[b]));
    printf("\nAll Accuracy: %.2f%%",accuracy(all,80,100));
    printf("\nSelected Accuracy: %.2f%%",accuracy(pop[b],80,100));

    return 0;
}