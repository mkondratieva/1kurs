#include<stdio.h>    
#include<stdlib.h>           
#include<time.h>
#define L 5
void pr(int  c[],size_t n);
void task(int  *,size_t *n);//модификация массива по подмножеству индексов
size_t init(int **);
int Min(int ,int);
int Min(int a,int b){return (a<b?a:b); }
int  queue(FILE *, int *, int *); //задача на очередь (№2)

int  queue(FILE *in, int *mass, int *n){
	int cur, a[L],max,min,diff=0,head;
	*n=0;
	while(fscanf(in,"%d",&cur)==1){
		mass[*n%L]=cur;	
		if(*n<L)head=0;else head=(1+*n%L)%L;
		min=max=mass[0];
		for(int k=0;k<Min(L,*n+1);k++){
			if(mass[k]>max)max=mass[k];
			if(mass[k]<min)min=mass[k];
		}
		if(max-min>=diff){
			diff=max-min;
			for(int i=0;i<Min(*n+1,L); i++)
				a[i]=mass[(i+head)%L];
		}
		(*n)++;
	}

	for(int i=0;i<Min(*n,L);i++)
		mass[i]=a[i];
	
	*n=Min(L,*n);
	return diff;
}


void task(int  *a,size_t *k){ 
//В целочисленном массиве в рамках подмножества элементов, меньших 3,
//заменить пары соседних элементов данного подмножества, на их сумму (т.е. на один элемет)
//Сосед понимается  в смысле исходного массива
	size_t ind[*k]; //массив индексов элементов модифицирующего подмножества
	size_t j=0,left=0,new=0,n=*k;
	for(size_t i=0;i<n;i++)
		if(a[i]<3)ind[j++]=i;//заполняем его индексами элементов, меньших 3
//	pr(ind,j);// j -- размер массива индексов     
	if(!j) return;
	for(size_t i=1;i<j;i++){ //j==0?
		if(ind[i]== ind[i-1]+1){ 
			a[ind[i]]+=a[ind[i-1]]; 
			ind[i]=n; i+=1; continue;
		}
		ind[i-1]=n;
	}

	ind[j-1]=n; //  ????

	for(size_t right=0;right<j; right++)
		if(ind[right]!=n)
			ind[left++]=ind[right];
	j=left;
	//pr(ind,j);
	left=0;
	for(size_t right=0;right<n; right++){
		if(new<j&&right==ind[new]) {new++;continue;}
		a[left++]=a[right];
	}
	*k=left;

}

void pr(int  c[],size_t n){
	for(size_t i=0;i<n  //(n<10?n:10)
		;i++)
		printf("%d ",c[i]); 
	puts("");        
}
size_t init(int  **c){
	size_t n=//111111//
1+rand()%22
;	
	*c=(int *)malloc(n*sizeof(int));	
	for(size_t i=0;i<n;i++)
		(*c)[i]=rand()%9
; 
	return n;
}
int main(void){
{
	FILE *in=fopen("1.txt","r"),*out=fopen("2.txt","w");
	int ass[L],m;
	printf("%d",queue(in,ass,&m));
	for(int i=0;i<m;i++)
		fprintf(out,"%d ",ass[i]);
	return 0;
}
{	int *mass=NULL;
	size_t n;
	srand(time(NULL));
	n=init(&mass);
	puts("Begin");
	pr(mass,n);
	task(mass,&n);
	puts("end");
	pr(mass,n);
	free(mass); 
	return 0; 
}
}
