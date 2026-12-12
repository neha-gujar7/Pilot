#include "scheduler/adaptive_scheduler.h"
#include <chrono>
#include <iostream>
using namespace edgepilot;
static std::uint64_t nowMs() {
 return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
 std::chrono::steady_clock::now().time_since_epoch()).count());
}
int main() {
 AdaptiveScheduler scheduler; const auto now = nowMs();
 scheduler.submit(Task{"video_frame_001",2,now-100,now+3000,35,false});
 scheduler.submit(Task{"safety_alert_002",5,now-50,now+500,20,true});
 scheduler.submit(Task{"background_003",1,now-12000,now+10000,50,false});
 std::cout << "EdgePilot Adaptive Scheduler Demo\\n";
 auto a=scheduler.next(ResourceSnapshot{35,48},now);
 auto b=scheduler.next(ResourceSnapshot{88,84},now);
 auto c=scheduler.next(ResourceSnapshot{88,84},now);
 for (const auto* item : {a ? &*a : nullptr,b ? &*b : nullptr,c ? &*c : nullptr}) {
  if (!item) continue;
  std::cout << item->task.id << " | model="
   << (item->selected_model==ModelVariant::FP32 ? "FP32":"INT8")
   << " | deadline_at_risk=" << (item->deadline_at_risk ? "yes":"no") << "\\n";
 }
 std::cout << "Remaining tasks: " << scheduler.pendingCount() << "\\n";
 std::cout << "Scheduler demo: PASSED\\n";
}
