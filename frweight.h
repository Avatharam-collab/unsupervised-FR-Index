#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<math.h>
#include<time.h>
#define ROWS   640
#define COLS    10
#define num_class  2
#define new_clusters 2
#define f_e          1
#define f_d          1
/**************************************************************************
equivalance matrix
***************************************************************************/
void  equivalance_compute(double *d,double *d1, double **D,int r)
{   
int i,j,k;
int *count1;
double l1,l2,l3,l4,l5,l6;  
double *x1,*x2,*x4,*c,*v,sum1,sum3;
count1=(int *)calloc((2+1),sizeof(int));
c=(double *)calloc((2+1),sizeof(double));
v=(double *)calloc((2+1),sizeof(double));
x1=(double *)calloc(r+1,sizeof(double ));
x2=(double *)calloc(r+1,sizeof(double ));
x4=(double *)calloc(r+1,sizeof(double )); 
for(i=0;i<r;i++){
          x4[i]=d[i];
          x1[i]=d[i];
          x2[i]=d[i];
       }
                    //****************mean varaince of each class*********//////

for(k=1;k<=2;k++){
   count1[k-1]=0.0;sum1=0.0;sum3=0.0; 
   for(i=0;i<r;i++){        
      if(d1[i]==(double)k){ 
        count1[k-1]++;                                              
        sum1+=x4[i];    
      }   
   }
   c[k-1]=(sum1/(count1[k-1]));  
   //printf ("center=%lf",c[k-1]);     		              
   for(i=0;i<r;i++){                      
       if(d1[i]==(double)k){                 
         sum3+=(x4[i]-c[k-1])*(x4[i]-c[k-1]);
       }
   }
   v[k-1]=sqrt(sum3/(count1[k-1]));    //////////standarddevation=varince
   //printf ("variance=%lf",v[k-1]);                             
} 
                  /******************************variace*****************/      
            
for(i=0;i<r;i++){                   
   for(k=1;k<=2;k++){                                                              
      for(j=0;j<r;j++){   
       l1=0,l2=0,l3=0,l4=0,l5=0;    
       if(d1[j]==(double)k){       
        l1=x2[j]-x1[i]+(1+v[k-1]);
        l2=l1/(1+v[k-1]);
        l3=x1[i]-x2[j]+(1+v[k-1]);
        l4=l3/(1+v[k-1]);    
        l5=(l2<l4)?l2:l4;    
        D[i][j]=(l5<0)?0:l5;
      // printf("%lf\t", c->s_matrix[i][j]);
      // fprintf(fp,"%lf\t", c->s_matrix[i][j]);        
       }///end if//
       ///end for j 
      }
    } //end for k
   // fprintf(fp,"\n");
}

}
/**************************************************************************
making decision attribute 
***************************************************************************/
void decision_values(double **d,double **d1, double *d2, int r)
{
int i,j,k,k1;
       
  for(k1=1;k1<=2;k1++){          
   for(k=1;k<=2;k++){
      for(i=0;i<r;i++){//printf("%lf\t", d2[i]);
         if(d2[i]==k){          
               d[k1-1][i]=d1[k1-1][k-1];
               //printf("%lf", d[k1-1][i]);
          }  
       }
    }
  }
} 

/***************************************************************************
Finding lower and upper approximation of an attribute
***************************************************************************/
void lower_approximation(double *d,double **D,double **l,double *d1,double *v,int r)
{
int k,i,j,j1,i1;
int  *count,c=0;
double x1,x2,l1; 
double min,sum;
double *D1,**matrix,**M;
D1=(double *)calloc(r,sizeof(double ));
count=(int *)calloc(2,sizeof(int ));
matrix =(double **)calloc(r,sizeof(double* ));
M = (double **)malloc(2*sizeof(double*));  
for(i=0;i<r;i++)
matrix[i] =(double *)calloc(r,sizeof(double ));
for(k=0;k<2;k++)
   M[k] = (double *)calloc((ROWS),sizeof(double));      
        
   for(k=1;k<=2;k++){
      count[k-1]=0.0;sum=0.0;
      for(i=0;i<r;i++){
       D1[i]=l[k-1][i];//printf("\t%d-Number of decisions->%lf\n",k,D1[i]);
      }
      for(i=0;i<r;i++){
        if(d1[i]==k){         
        for(j=0;j<r;j++){
        x1=D[i][j];
        x2=D1[j];
        l1=1-x1+x2;           
        if(l1<1.0)//{
         matrix[count[k-1]][j]=l1;
        //  printf("%lf  ", c1->matrix[count[k-1]][j]);}
        else    // {   
         matrix[count[k-1]][j]=1.0;
        // printf("%lf  ",c1->matrix[count[k-1]][j]);}               
        } ///end for j
        min=matrix[count[k-1]][0];
       for(j1=0;j1<r;j1++){
           if(min>matrix[count[k-1]][j1]){
            min=matrix[count[k-1]][j1];}
         }
          
         M[k-1][count[k-1]]=min;     
       // printf("\nclass-%d   %d=%lf\t",k,count[k-1],M[k-1][count[k-1]]);    
      //  printf("k=%d--i=%d--%d\t",k,i,count[k-1]-1);
        count[k-1]++;                
        }////end if
        //printf("\n");       
      } ///end for i    
      for(i1=0;i1<count[k-1];i1++){           
        sum+= M[k-1][i1]*d[c++];
        }   
      v[k-1]=sum;     
    //printf("lower=%lf\n", v[k-1]);  
    }   
    for(i=0;i<r;i++)
    free (matrix[i]);
    for(k=0;k<2;k++)
    free( M[k]);   
    free (matrix);   
    free( M);  
    free(D1);
}

/***************************************************************************
Finding upper approximation of an attribute
***************************************************************************/
void upper_approximation(double *d,double **D,double **l,double *d1,double *v,int r)
{
int k,i,j,i1;
int  *count,c=0;
double x1,x2,l1; 
double min,sum;
double *D1,**matrix,**M;
D1=(double *)calloc(r,sizeof(double ));
count=(int *)calloc(2,sizeof(int ));
matrix =(double **)calloc(r,sizeof(double* ));
M = (double **)malloc(2*sizeof(double*));
for(i=0;i<r;i++)
matrix[i] =(double *)calloc(r,sizeof(double ));
for(k=0;k<2;k++)
M[k] = (double *)calloc((ROWS),sizeof(double));     
   for(k=1;k<=2;k++){
      count[k-1]=0.0;sum=0.0;
      for(i=0;i<r;i++){
       D1[i]=l[k-1][i];//printf("\nNumber of decisions->%lf\n",D[i]);c2->low_approxi1
      }
      for(i=0;i<r;i++){
        if(d1[i]==k){           
        for(j=0;j<r;j++){
        x1=D[i][j];
        x2=D1[j];
        l1=x1+x2-1;           
        if(l1>0)//{
         matrix[count[k-1]][j]=l1;
        //  printf("%lf  ", c1->matrix[count[k-1]][j]);}
        else    // {   
         matrix[count[k-1]][j]=0.0;
        // printf("%lf  ",c1->matrix[count[k-1]][j]);}               
        } ///end for j
        min=matrix[count[k-1]][0];
        for(j=0;j<r;j++){
           if(min<matrix[count[k-1]][j]){
            min=matrix[count[k-1]][j];}
           }
           M[k-1][count[k-1]]=min;              
        //   printf("\nclass-%d   %d=%lf\t",k,i,M[k-1][count[k-1]]);  
       //  printf("\nmax=%lf\t",M[k-1][count[k-1]-1]); 
        count[k-1]++;                 
        }////end if 
      } ///end for i  
      for(i1=0;i1<count[k-1];i1++){  
        sum+= M[k-1][i1]*d[c++];
        }   
      v[k-1]=sum;    
  //  printf("upper=%lf\n", v[k-1]);          
    }     
   for(i=0;i<r;i++)
    free (matrix[i]);
    for(k=0;k<2;k++)
    free( M[k]);   
    free (matrix);   
    free( M); 
    free(D1);
}





























