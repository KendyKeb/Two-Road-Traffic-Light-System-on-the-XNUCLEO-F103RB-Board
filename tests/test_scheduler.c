#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include "scheduler.h"
uint32_t __get_PRIMASK(void) {return 0U;}
void __disable_irq(void) {}
void __set_PRIMASK(uint32_t saved) {(void)saved;}
static unsigned tick=0U, at[32], ids[32], n=0U, per_count=0U;
static void A(void){at[n]=tick;ids[n++]=1;}
static void B(void){at[n]=tick;ids[n++]=2;}
static void C(void){at[n]=tick;ids[n++]=3;}
static void PER(void){per_count++;}
static void run(unsigned end){for(tick=1U;tick<=end;tick++){SCH_Update();SCH_Dispatch_Tasks();}}
int main(void){
    SCH_Init();n=0U;
    uint32_t a=SCH_Add_Task(A,5U,0U),b=SCH_Add_Task(B,8U,0U),c=SCH_Add_Task(C,12U,0U);
    assert(a && b && c);
    assert(SCH_Delete_Task(b));
    run(12U);
    assert(n==2U && ids[0]==1U && at[0]==5U && ids[1]==3U && at[1]==12U);
    assert(SCH_Task_Count()==0U);
    SCH_Init();n=0U;
    SCH_Add_Task(C,8U,0U);SCH_Add_Task(A,3U,0U);SCH_Add_Task(B,3U,0U);
    run(8U);
    assert(n==3U && at[0]==3U && at[1]==3U && at[2]==8U);
    SCH_Init();per_count=0U;
    SCH_Add_Task(PER,2U,2U);
    run(10U);
    assert(per_count==5U);
    SCH_Init();n=0U;
    SCH_Add_Task(A,4U,0U);run(10U);
    assert(n==1U && at[0]==4U);
    puts("PASS: relative delays, delete, same-deadline, periodic, one-shot");
    return 0;
}
