#include<stdio.h>    
#include<stdlib.h>           
#include<time.h>
void pr(int  c[],size_t n);
void task1(int  *,size_t *n);
void task(int  *,size_t *n);//модификация массива по подмножеству индексов
size_t init(int **);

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
			a[ind[i-1]]+=a[ind[i]]; ind[i-1]=n; i+=1; continue;
		}
		ind[i-1]=n;
	}

//	ind[0]=n;   ????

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
void task1(int  *a,size_t *k){ 
//В целочисленном массиве в рамках подмножества элементов, меньших 3,
//исключить все элементы данного подмножества, 
//имеющие слева меньшего соседа из того же подмножества. Сосед понимается 
//в смысле модифицируещего подмножества, а не исходного массива
	size_t ind[*k]; //массив индексов элементов модифицирующего подмножества
	size_t j=0,left=0,new=0,n=*k;
	for(size_t i=0;i<n;i++)
		if(a[i]<3)ind[j++]=i;//заполняем его индексами элементов, меньших 3
//	pr(ind,j);// j -- размер массива индексов     
	if(!j) return;
	for(size_t i=j-1;i>0;i--) //j==0?
		if(a[ind[i]]<= a[ind[i-1]])ind[i]=n;
//для массива ind в качестве null_value можно взять размер массива
//помечаем (меняем на nullvalue)  элементы ind, которые НЕ нужно удалять из массива а.
//Просматриваем массив ind с конца и если индекс таков, что элемент 
//в массиве а по этому индексу удалять не надо, меняем его на n

	ind[0]=n;
//первый элемент в ind нужно  пометить, т.к. соответствующий ему элемент массива а нужно оставить
//	pr(ind,j);
//удаляем двумя бегунками из массива ind элементы, равные n
//..........
//в ind остались только индесы, элементы с которыми нужно удалить из а.
//... 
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
	int *mass=NULL;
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
