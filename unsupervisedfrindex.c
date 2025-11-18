#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<math.h>
#include<time.h>
#include "frweight.h"
static int i1=0,i2,i3,i4,i5;
int arr[new_clusters];
double **data;
int    *num;
        
typedef struct{
               
         int     num2;           
        double  *a_values;                         ////a_values=attributevalues
        double  **s_matrix;                        ////s_matrix=similarity matrix
        double  **low_approx,**MIN,**MAX,*BND,*l_sum,*u_sum;       
} CLASS1; 
typedef struct{
        int      num_points,num_points1;  
        int      *num1;     
        double   **c_data,**a_c_data;
        double   **clusters1,**clusters3;         ///cluster3 =diagonal data
        int      clus_size1,clus_size2;    
        double   *mean,*variance,*mean1,*variance1;
        double   *distance,*distance1,*distance2,*distance3;
        double   *memb,*memb1,*memb2,*memb3,avg,avg1,avg2,avg3;
        double   **array,**array1;   
        double   *d_attributes,*d_attributes1;                ////decisioncol=decision attributevalues     
        double   *BND1,*BND2;       
        double   roughnes;   
        CLASS1    **c_attributes;                ////c_values=conditional attributevalues    
        CLASS1    *decisioncol;
        CLASS1    **c_attributes1;                ////c_values=conditional attributevalues    
        CLASS1    *decisioncol1;       
        CLASS1    **class1;
}CLASS;
typedef struct{
        CLASS  **class;
}IND;        
          
void intialize()
{
 int i,j;     
 data = (double **)malloc(sizeof(double *)*ROWS);
 num= (int *)malloc(sizeof(int)*new_clusters); 
 for(i=0;i<ROWS;i++)
 data[i]= (double *)malloc(sizeof(double )*COLS+1);
  
} 
void dataread()
{
 int i,j; 
 FILE *fp;
 fp=fopen("Gold_data_attribut.txt","r");
 for(i=0;i<ROWS;i++) {
    for(j=0;j<=COLS;j++)
    fscanf(fp,"%lf",&data[i][j]);
  }
  fclose(fp);     
}
void find_data_in_class(double **d, int r,int c,int C,int *n)//r=rows c=classes C=cols
{
int i,j,k,sum[num_class];

 for(j=0;j<c;j++){
    sum[j]=0;                       
    for(i=0;i<r;i++){
       if(d[i][C]== j+1)
         sum[j]+=1;
    }
  n[j]=sum[j];
 printf("%d\t", n[j]);
  } printf("\n\n");
}
void intialize1(IND *Ind)
{
int i,j,j1,j2,j3,j4,j5,j6;
int k,k1,d_p; 
find_data_in_class(data,ROWS,new_clusters,COLS,num);
printf("=======================================================\n");
 Ind->class = (CLASS **)malloc(sizeof(CLASS*)*new_clusters); 
 /* cluster3 meomry allocation*/
 for(k=0;k<new_clusters;k++){   
    Ind->class[k] =(CLASS *)malloc(sizeof(CLASS)); 
    Ind->class[k]->num_points = num[k];   
    d_p=0;                         
     for(k1=0;k1<new_clusters;k1++){
        if((k != k1) ){  //  && (Ind->class[k1]->num_points!= 0 )               
             d_p += num[k1];
        }
     }
     Ind->class[k]->num_points1=d_p;  
     //printf("%d--%d\t", Ind->class[k]->num_points+Ind->class[k]->num_points1,Ind->class[k]->num_points1);      
   }        
 for(i=0;i<new_clusters;i++){           
    Ind->class[i]->num1=(int *)malloc(sizeof(int)*num_class);           
    Ind->class[i]->c_data = (double **)malloc(sizeof(double *)* Ind->class[i]->num_points);  
    Ind->class[i]->a_c_data = (double **)malloc(sizeof(double *)* Ind->class[i]->num_points);   //a_c_data=data arranged in order  
    Ind->class[i]->mean = (double *)malloc(sizeof(double )* COLS+1);   
    Ind->class[i]->variance =(double *)malloc(sizeof(double )* COLS+1); 
    Ind->class[i]->mean1 =(double *)malloc(sizeof(double )* COLS+1);   
    Ind->class[i]->variance1 = (double *)malloc(sizeof(double )* COLS+1); 
    
    for(j=0;j<Ind->class[i]->num_points;j++){
       Ind->class[i]->c_data[j] = (double *)malloc(sizeof(double )* COLS+1);
       Ind->class[i]->a_c_data[j] = (double *)malloc(sizeof(double )* COLS+1);
       Ind->class[i]->clusters1 = (double **)malloc(sizeof(double *)* Ind->class[i]->num_points);  
    }     
    for(j=0;j<Ind->class[i]->num_points;j++){
        Ind->class[i]->clusters1[j]=(double *)malloc(sizeof(double )* COLS+1);   
     }      
   Ind->class[i]->clusters3 = (double **)malloc(sizeof(double *)* (Ind->class[i]->num_points1+1));
   for(j=0;j<(Ind->class[i]->num_points1+1);j++)
     Ind->class[i]->clusters3[j]=(double *)malloc(sizeof(double )* COLS+1); 
     
        
   /* Ind->class[i]->distance =(double *)malloc(sizeof(double )* Ind->class[i]->num_points);
    Ind->class[i]->distance1 =(double *)malloc(sizeof(double )* Ind->class[i]->num_points); 
    Ind->class[i]->distance2 =(double *)malloc(sizeof(double )*Ind->class[i]->num_points1 );
    Ind->class[i]->distance3 =(double *)malloc(sizeof(double )*Ind->class[i]->num_points1);
    Ind->class[i]->memb  = (double *)malloc(sizeof(double )* Ind->class[i]->num_points);  
    Ind->class[i]->memb1 = (double *)malloc(sizeof(double )* Ind->class[i]->num_points);  
    Ind->class[i]->memb2 = (double *)malloc(sizeof(double )* Ind->class[i]->num_points1);  
    Ind->class[i]->memb3 = (double *)malloc(sizeof(double )* Ind->class[i]->num_points1);
    Ind->class[i]->array = (double **)malloc(sizeof(double *)* 2); 
    Ind->class[i]->array1 = (double **)malloc(sizeof(double *)* 2); 
    Ind->class[i]->BND1 = (double *)malloc(sizeof(double )* 2); 
    Ind->class[i]->BND2 = (double *)malloc(sizeof(double )* 2); 
    Ind->class[i]->class1 = (CLASS1 **)malloc(sizeof(CLASS1*)*num_class);               
     Ind->class[i]->c_attributes =(CLASS1 **)malloc(sizeof(CLASS1*)* COLS); 
     //  Ind->class[i]->c_attributes1 =(CLASS1 **)malloc(sizeof(CLASS1*)* COLS);
       Ind->class[i]->decisioncol= (CLASS1  *)malloc(sizeof(CLASS1 ));  
       Ind->class[i]->decisioncol->low_approx = (double **)calloc(2,sizeof(double*));      
       Ind->class[i]->d_attributes = (double *)malloc((ROWS)*sizeof(double));             
    for(j3=0;j3<COLS-79;j3++) { 
        Ind->class[i]->c_attributes[j3] = (CLASS1 *)malloc((ROWS)*sizeof(CLASS1 ));  
      //  Ind->class[i]->c_attributes1[j3] = (CLASS1 *)malloc((ROWS)*sizeof(CLASS1 ));
      //  Ind->class[i]->c_attributes[j3]->a_values = (double *)malloc((ROWS)*sizeof(double));     
        Ind->class[i]->c_attributes[j3]->s_matrix = (double **)malloc((ROWS)*sizeof(double*));       
      //  Ind->class[i]->c_attributes[j3]->MIN = (double **)malloc(2*sizeof(double*));     
      //  Ind->class[i]->c_attributes[j3]->MAX = (double **)malloc(2*sizeof(double*));    
     //   Ind->class[i]->c_attributes[j3]->BND = (double *)malloc(2*sizeof(double));    
      //  Ind->class[i]->c_attributes[j3]->l_sum = (double *)malloc(2*sizeof(double));
      //  Ind->class[i]->c_attributes[j3]->u_sum = (double *)malloc(2*sizeof(double));         
       for(j4=0;j4<ROWS;j4++){  
        Ind->class[i]->c_attributes[j3]->s_matrix[j4] = (double *)malloc((ROWS)*sizeof(double));
        }
         for(j6=0;j6<2;j6++){
           Ind->class[i]->c_attributes[j3]->MIN[j6] = (double *)malloc((ROWS)*sizeof(double));      
           Ind->class[i]->c_attributes[j3]->MAX[j6] = (double *)malloc((ROWS)*sizeof(double));          
         }      
     }   
    for(j5=0;j5<2;j5++) {  
      Ind->class[i]->array[j5] = (double *)malloc(sizeof(double )* 2);                      
      Ind->class[i]->decisioncol->low_approx[j5] = (double *)malloc((ROWS)*sizeof(double));    
      }    */           
                              
  }    //end for i                

}

void allocatedataintocluster(double **d, double **c_d,int num_points, int C) //allocate data (d) into clusters (C)
{
int i,j,k;    
       for(i=0;i<num_points;i++){
         for(j=0;j<=C;j++){
              c_d[i][j]=d[i1][j];        
              //fprintf(fp,"%lf\t", c_d[i][j]);               
             }     //fprintf(fp,"%d\n",i1);    
            i1++;         
       }         
} 
void arrang_order(double **d,double **c,int clas, int r,int C)
{
int i,i2=0,j,k,sum[clas],count[r];
for(i=0;i<r;i++)
count[i]=0;
   for(k=0;k<clas;k++){ 
      sum[k]=0;       
      for(i=0;i<r;i++){
        if(d[i][C]==(double)k+1){    //printf("%lf--%d\t",d[i][C-1],i);          
            count[sum[k]]=i;
            sum[k]++;                   
         }
       }
    
      for(i=0;i<sum[k];i++){ //  printf("sum=%d--%d\t",sum[k],count[i]);
       for(j=0;j<=C;j++) { 
        c[i2][j]= d[count[i]][j]; 
        //fprintf(fp,"%lf\t", c[i2][j]); 
       }//fprintf(fp,"\n"); 
        i2++;             
     }
   }     
    
  /* for(k=0;k<clas;k++){        //fprintf(fp,"sum%d\n\n", sum[k]);      
    printf("avathar%d\n",sum[k]);
     for(i=0;i<sum[k];i++){
       for(j=0;j<=C;j++) { 
        c[i2][j]= d[count[k][i]][j]; 
        fprintf(fp,"%lf\t", c[i2][j]); 
       }  
        i2++;   fprintf(fp,"\n");   
     }
    }
     printf("avathar\n");*/
}
void sendclassdata(CLASS *c1)
{       
    allocatedataintocluster(data,c1->c_data,c1->num_points,COLS); 
    arrang_order(c1->c_data,c1->a_c_data,num_class,c1->num_points,COLS);                                           
   
}

void intradistance(IND *Ind)
{
int i,j,k,k1,k2,val;


//FILE *fp1;
//fp1=fopen("arrangeddata.txt","w"); 
 for(i=0;i<new_clusters;i++){
     //fprintf(fp1,"cluster_%d\n",i);   
     // printf("\navathar%d\n",i);                                                            
   sendclassdata(Ind->class[i]);
 }   
  for(k=0;k<new_clusters;k++){    
   i5=0;                         
   for(k1=0;k1<new_clusters;k1++){
     if((k == k1) && (Ind->class[k1]->num_points!= 0)){   
           i3=0; 
        for(i=0;i<Ind->class[k1]->num_points;i++){
           for(j=0;j<=COLS;j++){                                      
            Ind->class[k]->clusters1[i3][j]=Ind->class[k1]->a_c_data[i][j];
            }
            i3++;
        }
      }
     else{
       for(i=0;i<Ind->class[k1]->num_points;i++){
          for(j=0;j<=COLS;j++){                    
            Ind->class[k]->clusters3[i5][j] = Ind->class[k1]->a_c_data[i][j];
           }
           i5++;
         }
      }      
    }//end for k1
    Ind->class[k]->clus_size1=i3;           
    Ind->class[k]->clus_size2=i5;  
  //  printf("%d--%d\t",Ind->class[k]->clus_size1,Ind->class[k]->clus_size2);     
  }//end for k   
// fclose(fp1);  
}

/******************************************************
make each class data into two clusters

/******************************************************************************
mean-variance
*******************************************************************************/
void meanwithin_eachcluster(double **c, double *m, int r, int C)//r=rows c=classes C=cols
{
int i,j,k;
double sum,sum1[C];
   
    for(i=0;i<C;i++){
       sum1[i]=0.0;sum=0.0;
     if(r!=0){
       for(j=0;j<r;j++){
          sum+=c[j][i];
       }
       sum1[i]=sum /(double)r;
       m[i]=sum1[i];
      // fprintf(fp1,"mean=%lf\t",m[i]);
      }  
      else{
       m[i]=0.0; 
    // fprintf(fp1,"%lf\t",m[i]);
      }
    }
    
}
void variancewithin_eachcluster(double **c, double *m, double *v,int r, int C)//r=rows c=classes C=cols
{
int i,j,k;
double sum,sum1[C];

    for(i=0;i<C;i++){
       sum1[i]=0.0;sum=0.0;
     if(r!=0){
       for(j=0;j<r;j++){
          sum+=pow((c[j][i]-m[i]),2);
       }
       sum1[i]=sqrt(sum/(double)r);                     //standard deviation
       v[i]=sum1[i];
    // fprintf(fp1,"vara=%lf\t",v[i]);
      }  
      else{
       v[i]=0.0; 
     // fprintf(fp1,"%lf\n",v[i]);
      }
    }
    
     
}


void sendwithinclassdata(CLASS *c1)
{ 
meanwithin_eachcluster(c1->clusters1,c1->mean,c1->clus_size1,COLS);
variancewithin_eachcluster(c1->clusters1,c1->mean,c1->variance,c1->clus_size1,COLS);
meanwithin_eachcluster(c1->clusters3,c1->mean1,c1->clus_size2,COLS);
variancewithin_eachcluster(c1->clusters3,c1->mean1,c1->variance1,c1->clus_size2,COLS);
}
void mean_variance(IND *Ind)
{
int i,k,k1,k2;
FILE *fp1;
//fp1=fopen("means.txt","w"); 
 for(i=0;i<num_class;i++){                                                                      
   sendwithinclassdata(Ind->class[i]);  
 }              
 //fclose(fp1); 
}
/********************************************************************************
Distance and memership
**********************************************************************************/
void distance_center(double **d, double *m,double *v, double *dist,int r, int C)
{
 int i,j;
 double sum,sum1;
 for(i=0;i<r;i++){sum=0.0;sum1=0.0;
    for(j=0;j<C;j++){    
      sum+=((d[i][j]-m[j])/(v[j]+0.000001))*((d[i][j]-m[j])/(v[j]+0.000001));      
      }      
    dist[i]=sqrt(sum);
    //printf("%d-->%lf\t",i,dist[i]);
  }       
} 

double find_membership(double *d,double *m,int r,double z)
{
int i;
double d1,d2,d3,d4,sum4;
     for(i=0;i<r;i++){   d1=0;d2=0;d3=0;d4=0;                           
            d1=d[i]/(double)f_d;   
    	    d2=pow(d1,f_e);
            d3=1.0+d2;
            d4=(double)1/d3;
            m[i]=d4;
            //printf("%d=%lf\t",i, m[i]);        
        }
    //fp1=fopen("desiredoutput.txt","w"); 
    sum4=0.0;       
  	for(i=0;i<r;i++){           
         sum4+=m[i];
      }
     z=(double)sum4/r;
  //  printf("average=%lf\t",z);
    return (z);
    //fprintf(fp1,"\n");          
  // fclose(fp1);     
}

void find_means_of_other_clusters(CLASS *c1)
{
     
 distance_center(c1->clusters1, c1->mean,c1->variance,c1->distance,c1->clus_size1,COLS);//within the cluster distance
 distance_center(c1->clusters1, c1->mean1,c1->variance1,c1->distance1,c1->clus_size1,COLS);//outside the cluster distance
  /*******************************************************
 compliment of class in each cluster
 *******************************************************/
 distance_center(c1->clusters3, c1->mean1,c1->variance1,c1->distance2,c1->clus_size2,COLS);//within the cluster distance
 distance_center(c1->clusters3, c1->mean,c1->variance,c1->distance3,c1->clus_size2,COLS);//outside the cluster distance
 /****************************************************************************
 with in the class
 *****************************************************************************/
 c1->avg=find_membership(c1->distance,c1->memb,c1->clus_size1,c1->avg);//avge of memb of the patterns within the cluster 
 c1->avg1=find_membership(c1->distance1,c1->memb1,c1->clus_size1,c1->avg1);//avge of memb of the patterns outside the cluster 
 // printf("%lf\t%lf\t",c2->avg,c2->avg1);
  
 /*******************************************************
 compliment of class in each cluster
 *******************************************************/
 c1->avg2=find_membership(c1->distance2,c1->memb2,c1->clus_size2,c1->avg2);//avge of memb of the patterns within the cluster
 c1->avg3=find_membership(c1->distance3,c1->memb3,c1->clus_size2,c1->avg3);//avge of memb of the patterns outside the cluster 
 // printf("%lf\t%lf\t",c2->avg2,c2->avg3);
 /********************************************************
 similariy matrix
 **********************************************************/
 free(c1->distance);free(c1->memb);
 free(c1->distance1);free(c1->memb1);
 free(c1->distance2);free(c1->memb2);
 free(c1->distance3);free(c1->memb3); 
  
}
void membership_lower_upper(IND *Ind)
{
int i,k,k1,k2;
int j,j3,j4,j6,j5;
double  val, sum=0.0;
//FILE *fp1;
//fp1=fopen("mmembes1.txt","w"); 
 for(i=0;i<num_class;i++){         
    Ind->class[i]->distance =(double *)malloc(sizeof(double )* Ind->class[i]->num_points);
    Ind->class[i]->distance1 =(double *)malloc(sizeof(double )* Ind->class[i]->num_points); 
    Ind->class[i]->distance2 =(double *)malloc(sizeof(double )*Ind->class[i]->num_points1 );
    Ind->class[i]->distance3 =(double *)malloc(sizeof(double )*Ind->class[i]->num_points1);
    Ind->class[i]->memb  = (double *)malloc(sizeof(double )* Ind->class[i]->num_points);  
    Ind->class[i]->memb1 = (double *)malloc(sizeof(double )* Ind->class[i]->num_points);  
    Ind->class[i]->memb2 = (double *)malloc(sizeof(double )* Ind->class[i]->num_points1);  
    Ind->class[i]->memb3 = (double *)malloc(sizeof(double )* Ind->class[i]->num_points1);
   /****************function call*************/     
    find_means_of_other_clusters(Ind->class[i]);   
    /*******************************************/ 
   }
} 
void makecondition_decisionattrib(IND *Ind)
{
int i,i1,k,k1,k2,z;
int j,j3,j4,j6,j5,size1=0,size2=0;

  for(i=0;i<num_class;i++){ 
    size1=Ind->class[i]->clus_size1; size2=Ind->class[i]->clus_size2;
    printf("%d--%d\n",size1,size2);
    Ind->class[i]->class1 = (CLASS1 **)malloc(sizeof(CLASS1*)*num_class); 
    Ind->class[i]->c_attributes =(CLASS1 **)malloc(sizeof(CLASS1*)* COLS);
    Ind->class[i]->array = (double **)malloc(sizeof(double *)* 2);    
    Ind->class[i]->decisioncol= (CLASS1  *)malloc(sizeof(CLASS1 )); 
    Ind->class[i]->decisioncol->low_approx = (double **)calloc(2,sizeof(double*));      
    Ind->class[i]->d_attributes = (double *)malloc((ROWS)*sizeof(double));
    for(j5=0;j5<2;j5++) {  
      Ind->class[i]->array[j5] = (double *)malloc(sizeof(double )* 2);                      
      Ind->class[i]->decisioncol->low_approx[j5] = (double *)malloc((ROWS)*sizeof(double));    
    }  
  for(j=0;j<COLS;j++){      
     Ind->class[i]->c_attributes[j] = (CLASS1 *)malloc((ROWS)*sizeof(CLASS1 ));                         
     Ind->class[i]->c_attributes[j]->a_values = (double *)malloc((ROWS+1)*sizeof(double)); 
   } 
 for(j=0;j<COLS;j++){     
     for(i1=0;i1<size1;i1++){       
        Ind->class[i]->c_attributes[j]->a_values[i1] =  Ind->class[i]->clusters1[i1][j];                                     
      } 
     for(i1=0;i1<size2;i1++){  
        Ind->class[i]->c_attributes[j]->a_values[size1+i1] =  Ind->class[i]->clusters3[i1][j];           
       }  
   }//end j 
   for(i1=0;i1<size1;i1++)
   free(Ind->class[i]->clusters1[i1]);
   for(i1=0;i1<size2;i1++)   
   free(Ind->class[i]->clusters3[i1]);
   free(Ind->class[i]->clusters1);
   free(Ind->class[i]->clusters3);
   for(i1=0;i1<size1;i1++) {
    Ind->class[i]->d_attributes[i1] = 1.0;  }  
    Ind->class[i]->array[0][0]=Ind->class[i]->avg;   //within class
    Ind->class[i]->array[0][1]=Ind->class[i]->avg1;
   
    for(i1=0;i1<size2;i1++){ //printf("%d\t",  c3->num3);
    Ind->class[i]->d_attributes[size1+i1] = 2.0; }
    Ind->class[i]->array[1][0]=Ind->class[i]->avg3; //within class
    Ind->class[i]->array[1][1]=Ind->class[i]->avg2;   
  }//end i
} 
void roughnessofcluster(IND *Ind)  
{
int i,i1,j,j3,j4;
double sum,sum1,sum2,sum3,sum4,sum5,sum6=0;
  for(i=0;i<num_class;i++){ 
      for(j3=0;j3<COLS;j3++){  
      // printf("col==%d\n",j3);
      Ind->class[i]->c_attributes[j3]->s_matrix = (double **)malloc((ROWS)*sizeof(double*));  
      Ind->class[i]->c_attributes[j3]->l_sum = (double *)malloc(2*sizeof(double));
      Ind->class[i]->c_attributes[j3]->u_sum = (double *)malloc(2*sizeof(double));         
      for(j4=0;j4<ROWS;j4++){  
        Ind->class[i]->c_attributes[j3]->s_matrix[j4] = (double *)malloc((ROWS)*sizeof(double));
      }
    /*****************function call******/
    decision_values(Ind->class[i]->decisioncol->low_approx,Ind->class[i]->array,Ind->class[i]->d_attributes,Ind->class[i]->clus_size1+Ind->class[i]->clus_size2);
    equivalance_compute(Ind->class[i]->c_attributes[j3]->a_values,Ind->class[i]->d_attributes,Ind->class[i]->c_attributes[j3]->s_matrix,Ind->class[i]->clus_size1+Ind->class[i]->clus_size2);//Ind->class[i]->c_attributes[j3]->MIN,
    lower_approximation(Ind->class[i]->c_attributes[j3]->a_values,Ind->class[i]->c_attributes[j3]->s_matrix,Ind->class[i]->decisioncol->low_approx,Ind->class[i]->d_attributes,Ind->class[i]->c_attributes[j3]->l_sum,Ind->class[i]->clus_size1+Ind->class[i]->clus_size2);      
    upper_approximation(Ind->class[i]->c_attributes[j3]->a_values,Ind->class[i]->c_attributes[j3]->s_matrix,Ind->class[i]->decisioncol->low_approx,Ind->class[i]->d_attributes,Ind->class[i]->c_attributes[j3]->u_sum,Ind->class[i]->clus_size1+Ind->class[i]->clus_size2);        
    /*******************************************************/
      //free(Ind->class[i]->c_attributes[j3]->a_values);
      for(j4=0;j4<ROWS;j4++){     
      free(Ind->class[i]->c_attributes[j3]->s_matrix[j4]); }  
      free(Ind->class[i]->c_attributes[j3]->s_matrix); 
    }//end j3        

 Ind->class[i]->BND1 = (double *)malloc(sizeof(double )* 2); 
   if(Ind->class[i]->clus_size2 !=0){
     sum2=0;
    for(i1=0;i1<2;i1++)
      {sum=0;sum1=0;sum3=0;sum4=0.0;sum5=0;
      for(j=0;j<COLS;j++)
       {
        sum+=Ind->class[i]->c_attributes[j]->l_sum[i1];          
        sum1+=Ind->class[i]->c_attributes[j]->u_sum[i1];            
       }
       printf("rouhg=%lf\n",(1-(sum/sum1)));
      if((i1+1)==1){
        //printf("%lf-%lf\n",sum,sum1);
        Ind->class[i]->BND1[i1]=(double)(1-((sum/sum1)+0.000001));      
        sum2+=(Ind->class[i]->BND1[i1]*log(Ind->class[i]->BND1[i1]/2.7));//+(1-c1->BND1[i])*log(1-(c1->BND1[i]/2.7))
         
      }
    }//end for
  }  
  else {
    sum3=0;
   for(i1=0;i1<2;i1++)
     {sum=0;sum1=0;
     for(j=0;j<COLS;j++)
     {
      sum+=Ind->class[i]->c_attributes[j]->l_sum[i1];    
      sum1+=Ind->class[i]->c_attributes[j]->u_sum[i1];       
     }
     //printf("rouhg=%lf\n",(1-(sum/sum1)));
     if((i+1)==1){
      Ind->class[i]->BND1[i1]=(double)(1-(sum/sum1)+0.000001); 
	 // printf("rouhg=%lf\n",(1-(sum/sum1)));           
      sum3+=(Ind->class[i]->BND1[i1]*log(Ind->class[i]->BND1[i1]/2.7));
      }
    }           
   }//end else
    Ind->class[i]->roughnes =(-((sum2+sum3)/2));
    printf("eachcluster-index=%lf\n",(Ind->class[i]->roughnes));                            
    sum6+=Ind->class[i]->roughnes;      
  }//end i
   printf("final_index=%lf\n",(sum6 /(num_class)));  
}
int main()
{    
IND Ind;  
clock_t start, end;
start = clock();
intialize(); 
dataread();  
intialize1(&Ind);
intradistance(&Ind);
mean_variance(&Ind);
membership_lower_upper(&Ind);
makecondition_decisionattrib(&Ind);
roughnessofcluster(&Ind); 
  /* Code you want timed here */
end = clock();
printf("{clock(): S %10lu E %10lu milli secondsD %15.10f}\n", start,end,((end-start)/(double) CLOCKS_PER_SEC)/1000); 
printf("Time elapsed: %f\n", (((double)clock() - start) / CLOCKS_PER_SEC)/1000);   
printf("end of the program\n");
getch();
return 0;
}

 
