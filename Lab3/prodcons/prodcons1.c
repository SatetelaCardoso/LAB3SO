/*
 * prodcons.c - producers-consumers
 */
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>


#define N_TA 6
#define N_TB 6
#define N_TC 6
#define N_ELEMS 6
#define MNX 6
#define QTD 6
int Buffer[N_ELEMS];
pthread_mutex_t Mutex;

int counter=0;


void* tarefa1(void* ptr)
{
   //pthread_mutex_lock(&Mutex);
   if(counter<5){
      counter++;
   }
   printf("tarefa1: counter =%d\n",counter);
   //pthread_mutex_unlock(&Mutex);
   return NULL;
}


void* tarefa2(void* ptr)
{
  pthread_mutex_lock(&Mutex);
   if(counter>=5 && counter<15){
      counter++;
   }
   printf("tarefa2: counter =%d\n",counter);
   pthread_mutex_unlock(&Mutex);
   return NULL;
}

void* tarefa3(void* ptr)
{
   pthread_mutex_lock(&Mutex);
   if(counter>=15){
      counter++;
   }
   printf("tarefa3: counter  =%d\n",counter);
   pthread_mutex_unlock(&Mutex);
    
   return NULL;
}



int main()
{
   pthread_mutex_init(&Mutex,NULL);
  pthread_t tid_p[N_TA], tid_c[N_TB], tid_x[N_TC];
   int id_p[N_TA], id_c[N_TB],id_v[N_TC];
   int i;

   for (i = 0; i < N_TA; i++) {
      id_p[i] = i;
      if (pthread_create(&tid_p[i], NULL, tarefa1, (void*)&id_p[i]) != 0){
         printf("Error creating thread.\n");
         return -1;
      }
   }
    
   for (i = 0; i < N_TB; i++) {
      id_c[i] = i;
      if (pthread_create(&tid_c[i], NULL, tarefa2, (void*)&id_c[i]) != 0){
         printf("Error creating thread.\n");
         return -1;
      }
   }
    
for (i = 0; i < N_TC; i++) {
      id_c[i] = i;
      if (pthread_create(&tid_c[i], NULL, tarefa3, (void*)&id_v[i]) != 0){
         printf("Error creating thread.\n");
         return -1;
      }
   }
   for (i = 0; i < N_TA; i++) {
      if(pthread_join(tid_p[i], NULL) != 0) {
         printf("Error joining thread.\n");
         return -1;
      }
   }

   for (i = 0; i < N_TB; i++) {
      if(pthread_join(tid_c[i], NULL) != 0) {
         printf("Error joining thread.\n");
         return -1;
      }
   }

     for (i = 0; i < N_TC; i++) {
      if(pthread_join(tid_x[i], NULL) != 0) {
         printf("Error joining thread.\n");
         return -1;
      }
   }

  


   printf("Done.\n");
   return 0;
}
