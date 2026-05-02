/*
 * thread.c - counter thread
 */

#include <stdio.h>
#include <pthread.h>


int Counter = 0;
int N = 30;
pthread_mutex_t Mutex;

void* thr_incr(void* ptr)
{
   
      while (Counter < 20) {
         Counter++;
      }
   
   return NULL;
}

void* trr_inc_even(void* counter){
  int i=0;
   pthread_mutex_lock(&Mutex);
   if(Counter%2==0 && Counter<20){
      Counter++;
      /**while(i<=20){
          counter=counter + i;
          i++;
      }*/
   }
   pthread_mutex_unlock(&Mutex);

   printf("[E] Counter = %d\n",Counter);

   return NULL;

}

void thr_inc_odd(void* counter){
  int i=0;
  pthread_mutex_lock(&Mutex);
     if(Counter%2!=0 && Counter<20){
     Counter++;
      /**while(i<=20){
          counter=counter + i;
          i++;
       }*/
   }
   pthread_mutex_unlock(&Mutex);

   printf("[O] Counter = %d\n",Counter);

   return NULL;

}

void* thr_incrementer(void* id){
   pthread_t cod=*(pthread_t*)id;
  

   //pthread_mutex_lock(&Mutex);
   if(cod==(Counter%N)){
      Counter++;
      
   }
  // pthread_mutex_unlock(&Mutex);

   printf("Codigo da tarefa = %lu\n",(unsigned long)cod);

   return NULL;

}

int main()
{
   pthread_t tid, tid1;
   pthread_mutex_init(&Mutex,NULL);
   int i = 0;
   
   while(i<N){
      pthread_t tid;
      pthread_create(&tid, NULL, thr_incrementer ,&tid);
     
      i++;
   }
        
   printf("Finished: Counter=%d\n",Counter);
   return 0;
}
