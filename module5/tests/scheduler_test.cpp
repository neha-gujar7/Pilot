#include "scheduler/adaptive_scheduler.h"
#include <cassert>
#include <iostream>
using namespace edgepilot;
int main() {
 const std::uint64_t now=100000;
 AdaptiveScheduler s;
 s.submit(Task{"low",1,now-1000,now+10000,10,false});
 s.submit(Task{"high",5,now-100,now+10000,10,false});
 auto a=s.next(ResourceSnapshot{20,30},now);
 assert(a && a->task.id=="high" && a->selected_model==ModelVariant::FP32);
 auto b=s.next(ResourceSnapshot{90,30},now);
 assert(b && b->task.id=="low" && b->selected_model==ModelVariant::INT8);
 assert(s.empty() && !s.next(ResourceSnapshot{},now));
 AdaptiveScheduler aging;
 aging.submit(Task{"old_low",1,now-60000,now+50000,10,false});
 aging.submit(Task{"new_high",2,now,now+50000,10,false});
 auto c=aging.next(ResourceSnapshot{},now);
 assert(c && c->task.id=="old_low");
 std::cout << "Scheduler tests: PASSED\\n";
}
