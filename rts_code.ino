struct Task { 
  const char* name; 
  unsigned long period;       // in ms 
  unsigned long exec_time;    // simulated 
execution time (ms) 
  unsigned long deadline;     // deadline (ms) 
  unsigned long next_release; // next release 
time 
  unsigned long last_start; 
  bool active; 
}; 
// ----- Define Tasks ----- 
Task tasks[] = { 
  {"Motion", 1000, 200, 1000, 0, 0, false},       // 
T1 
  {"PathPlanning", 2000, 500, 2000, 0, 0, 
false}, // T2 
  {"Telemetry", 5000, 1000, 5000, 0, 0, false},   
// T3 
  {"Diagnostics", 10000, 1000, 10000, 0, 0, 
false} // T4 
}; 
const int NUM_TASKS = sizeof(tasks) / 
sizeof(tasks[0]); 
 
// ----- Scheduler mode ----- 
enum SchedulerMode { RMS, EDF }; 
SchedulerMode mode = RMS; 
bool lastButtonState = LOW;   // Default LOW 
since Nucleo button is active HIGH 
 
// ----- Metrics ----- 
unsigned long last_metrics_time = 0; 
unsigned long total_busy_time = 0; 
unsigned long deadline_misses = 0; 
unsigned long task_executed_count = 0; 
// Setup 
void setup() { 
  pinMode(LED_BUILTIN, OUTPUT); 
  pinMode(PC13, INPUT); // Nucleo User 
Button B1 is active HIGH (no pullup needed) 
  Serial.begin(115200); 
  delay(1000); 
  
Serial.println("======================
 ====================="); 
  Serial.println("Autonomous Warehouse 
Robot Controller"); 
  Serial.println("Board: STM32F446RE 
(Nucleo-64)"); 
  Serial.println("Scheduler Comparison: RMS 
vs EDF"); 
  
Serial.println("======================
 ====================="); 
 
  // Initialize release times so EDF works 
properly 
  for (int i = 0; i < NUM_TASKS; i++) { 
    tasks[i].next_release = tasks[i].period; 
  } 
 
  printTheoreticalUtilization(); 
  last_metrics_time = millis();  
 
  Serial.println("Current Scheduler: RMS 
(default)"); 
  Serial.println("Press the BLUE User Button 
(B1) to switch to EDF mode."); 
} 
// Theoretical Utilization 
void printTheoreticalUtilization() { 
  float rms_util = 0, edf_util = 0; 
  for (int i = 0; i < NUM_TASKS; i++) { 
    float ci = tasks[i].exec_time; 
    float ti = tasks[i].period; 
    rms_util += ci / ti; 
    edf_util += ci / ti; 
  } 
  float n = NUM_TASKS; 
  float rms_bound = n * (pow(2, (1.0 / n)) - 1); 
 
  Serial.println("---------- Theoretical CPU 
Utilization ----------"); 
  Serial.print("RMS Theoretical Utilization 
(U): "); 
  Serial.print(rms_util * 100, 2); 
  Serial.println("%"); 
  Serial.print("RMS Utilization Bound 
(Umax): "); 
  Serial.print(rms_bound * 100, 2); 
  Serial.println("%"); 
  Serial.print("EDF Theoretical Utilization: "); 
  Serial.print(edf_util * 100, 2); 
  Serial.println("% (can reach up to 100%)"); 
  Serial.println("-------------------------------------------------"); 
} 
// Simulated Task Work 
void runTask(Task &t) { 
  unsigned long start = millis(); 
  t.last_start = start; 
  t.active = true; 
 
  if (strcmp(t.name, "Motion") == 0) { 
    digitalWrite(LED_BUILTIN, 
!digitalRead(LED_BUILTIN)); 
    Serial.println("Motion: Motor control 
update..."); 
  }  
  else if (strcmp(t.name, "PathPlanning") == 0) 
{ 
    Serial.println("PathPlanning: Recalculating 
route..."); 
    for (volatile int i = 0; i < 12000; i++); // 
simulate heavy load 
  }  
  else if (strcmp(t.name, "Telemetry") == 0) { 
    Serial.println("Telemetry: Position OK, 
Battery 98%"); 
  }  
  else if (strcmp(t.name, "Diagnostics") == 0) { 
    Serial.println("Diagnostics: All systems 
normal"); 
  } 
 
  while (millis() - start < t.exec_time); // 
simulate duration 
  unsigned long end = millis(); 
  total_busy_time += (end - start); 
  task_executed_count++; 
  t.active = false; 
 
} 
// RMS Scheduler 
int selectTaskRMS(unsigned long 
current_time) { 
  int selected = -1; 
  for (int i = 0; i < NUM_TASKS; i++) { 
    if (current_time >= tasks[i].next_release) { 
      if (selected == -1 || tasks[i].period < 
tasks[selected].period) 
        selected = i; 
    } 
  } 
  return selected; 
} 
// EDF Scheduler 
int selectTaskEDF(unsigned long 
current_time) { 
  int selected = -1; 
  for (int i = 0; i < NUM_TASKS; i++) { 
    if (current_time >= tasks[i].next_release) { 
      unsigned long deadline_time = 
tasks[i].next_release + tasks[i].deadline; 
      if (selected == -1 || 
          deadline_time < 
(tasks[selected].next_release + 
tasks[selected].deadline)) { 
        selected = i; 
      } 
      else if (deadline_time == 
(tasks[selected].next_release + 
tasks[selected].deadline)) { 
        if (tasks[i].period < 
tasks[selected].period) selected = i; 
      } 
    } 
  } 
  return selected; 
} 
// Runtime Metrics 
void printRuntimeMetrics() { 
  unsigned long now = millis(); 
  unsigned long elapsed = now - 
last_metrics_time; 
  if (elapsed >= 5000) { 
    float actual_util = (total_busy_time * 100.0) 
/ elapsed; 
    Serial.println("-------------------------------------------------"); 
    Serial.print("[Metrics] Mode: "); 
    Serial.print(mode == RMS ? "RMS" : 
"EDF"); 
    Serial.print(" | Actual CPU Utilization: "); 
    Serial.print(actual_util, 1); 
    Serial.print("% | Tasks Executed: "); 
    Serial.print(task_executed_count); 
    Serial.print(" | Deadline Misses: "); 
    Serial.println(deadline_misses); 
    Serial.println("-------------------------------------------------"); 
 
    total_busy_time = 0; 
    deadline_misses = 0; 
    task_executed_count = 0; 
    last_metrics_time = now; 
  } 
} 
// Main Loop 
void loop() { 
Page 10 of 10 
 
  unsigned long current_time = millis(); 
 
  // --- Mode toggle for RMS / EDF --- 
  bool buttonState = digitalRead(PC13); 
  if (buttonState == HIGH && lastButtonState 
== LOW) {  // Active HIGH fix 
    mode = (mode == RMS) ? EDF : RMS; 
    Serial.println(); 
    Serial.print("Switched to mode: "); 
    Serial.println(mode == RMS ? "RMS" : 
"EDF"); 
    Serial.print("Current Scheduler: "); 
    Serial.println(mode == RMS ? "RMS" : 
"EDF"); 
    delay(300); // debounce 
  } 
  lastButtonState = buttonState; 
 
  // --- Scheduler Logic --- 
  int idx = (mode == RMS) ? 
selectTaskRMS(current_time): 
selectTaskEDF(current_time); 
  if (idx != -1) { 
    runTask(tasks[idx]); 
    unsigned long end_time = millis(); 
 
    if (end_time - tasks[idx].last_start > 
tasks[idx].deadline) { 
      Serial.print("Deadline missed: "); 
      Serial.println(tasks[idx].name); 
      deadline_misses++; 
    } 
 
    tasks[idx].next_release = current_time + 
tasks[idx].period; 
  } 
  // --- Print Runtime Metrics --- 
  print printRuntimeMetrics(); 
}