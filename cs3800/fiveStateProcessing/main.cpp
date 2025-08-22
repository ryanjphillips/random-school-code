#include "process.h"
#include "ioModule.h"
#include "processMgmt.h"

#include <chrono> // for sleep
#include <thread> // for sleep
                  
// Function to loop through Process List and determine if any state isn't done (aka still have proccess not in the done state).
bool allProcessesComplete(const list<Process>& processList) {
    for (const auto& process : processList) {
        if (process.state != done) { 
            return false;
        }
    }
    return true; 
}

int main(int argc, char* argv[])
{
    // single thread processor
    // it's either processing something or it's not
    bool processorAvailable = true;

    // vector of processes, processes will appear here when they are created by
    // the ProcessMgmt object (in other words, automatically at the appropriate time)
    
    // Ready queue is a list of pointers to the process list. This way we can dynamically add and remove things from the ready queue and still
    // update the processList (which is used to output to the display)
    list<Process> processList;
    list<Process*> readyQueue;
    
    // this will orchestrate process creation in our system, it will add processes to 
    // processList when they are created and ready to be run/managed
    ProcessManagement processMgmt(processList);

    // this is where interrupts will appear when the ioModule detects that an IO operation is complete
    list<IOInterrupt> interrupts;   

    // this manages io operations and will raise interrupts to signal io completion
    IOModule ioModule(interrupts);  

    // Do not touch
    long time = 1;
    long sleepDuration = 50;
    string file;
    stringstream ss;
    enum stepActionEnum {noAct, admitNewProc, handleInterrupt, beginRun, continueRun, ioRequest, complete} stepAction;

    // Do not touch
    switch(argc)
    {
        case 1:
            file = "./procList.txt";  // default input file
            break;
        case 2:
            file = argv[1];         // file given from command line
            break;
        case 3:
            file = argv[1];         // file given
            ss.str(argv[2]);        // sleep duration given
            ss >> sleepDuration;
            break;
        default:
            cerr << "incorrect number of command line arguments" << endl;
            cout << "usage: " << argv[0] << " [file] [sleepDuration]" << endl;
            return 1;
            break;
    }

    processMgmt.readProcessFile(file);
    time = 0;
    
    // Processor is available at the start of the execution.
    processorAvailable = true;

    Process* nextReadyProcess = nullptr;

    //keep running the loop until all processes have been added and have run to completion
    while(processMgmt.moreProcessesComing() || !allProcessesComplete(processList))
    {
        //Update our current time step
        ++time;

        //let new processes in if there are any
        processMgmt.activateProcesses(time);

        //update the status for any active IO requests
        ioModule.ioProcessing(time);

        // Add Ready state to all process

        // If the processor is tied up running a process, then continue running it until it is done or blocks
        //   note: be sure to check for things that should happen as the process continues to run (io, completion...)

        if (processorAvailable == false) {
            stepAction = continueRun;   //admit a new process into 'ready'
            nextReadyProcess->state = processing;

            // Increment Remaining Processor Time
            nextReadyProcess->processorTime = nextReadyProcess->processorTime + 1;

            // Check if there are ioEvents ready and if so check the current time. If the current time ioeventtime issue IO Block.
            if (nextReadyProcess->ioEvents.size() != 0) {
                for (auto& ioevent: nextReadyProcess->ioEvents) {
                    if (ioevent.time == nextReadyProcess->processorTime) {
                        ioModule.submitIORequest(time, ioevent, *nextReadyProcess);
                        stepAction = ioRequest;
                        processorAvailable = true;
                        nextReadyProcess->state = blocked;
                        readyQueue.remove(nextReadyProcess); // Remove from readyQueue
                        break;  // Exit the loop once the first is found
                    }
                }
            }

            // Check if process is finished aka no more processing time.
            if (nextReadyProcess->processorTime >= nextReadyProcess->reqProcessorTime) {
                nextReadyProcess->state = done;
                stepAction = complete;
                nextReadyProcess->doneTime = time;
                readyQueue.remove(nextReadyProcess); // Remove from readyQueue
                // Free up the CPU
                processorAvailable = true;
            } 
        }

        //If the processor is free then you can choose the appropriate action to take, the choices (in order of precedence) are:
        // - admit a new process if one is ready (i.e., take a 'newArrival' process and put them in the 'ready' state)
        // - address an interrupt if there are any pending (i.e., update the state of a blocked process whose IO operation is complete)
        // - start processing a ready process if there are any ready

        else if (processorAvailable == true) {

            // Set all process to ready state
            
            Process* firstNewArrival = nullptr;

            for (auto& process : processList) {
                if (process.state == newArrival) {
                    firstNewArrival = &process;  // Store the address of the first found process
                    readyQueue.push_back(&process); // Store pointer to process in readyQueue           
                    stepAction = admitNewProc;
                    break;  // Exit the loop once the first is found
                }
            }

            // If there is no newArrival, we need to move to starting the next process or Interupt
            if (firstNewArrival != nullptr) {
                firstNewArrival->state = ready;
                processorAvailable = true;
                
            }

            // Logic to check if there are any interrupts
            else if (interrupts.size() > 0 ) {

                // Create Interrupt Proccess to null, to be used in loop
                Process* interruptProcess = nullptr;

                // Compare Against Proc ID and interrupt id to and pop if true
                for (auto& process : processList) {
                    if (process.id == interrupts.front().procID) {
                        interruptProcess = &process;
                        interruptProcess->state = ready;
                        stepAction = handleInterrupt;
                        readyQueue.push_back(interruptProcess); // Store pointer to process in readyQueue
                        processorAvailable = true;
                        interrupts.pop_front();
                        break;  // Exit the loop once the first is found
                    }
                }
            }

            // Start processing next ready process
            else if (!readyQueue.empty()) {
              nextReadyProcess = readyQueue.front(); // Get the first process in readyQueue
              nextReadyProcess->state = processing; // Set to processing state
              readyQueue.pop_front(); // Remove from readyQueue
              stepAction = beginRun;
              processorAvailable = false; // Mark processor as busy
            } else {
              stepAction = noAct;

            }
        }

        // Leave the below alone (at least for final submission, we are counting on the output being in expected format)
        cout << setw(5) << time << "\t"; 
        
        switch(stepAction)
        {
            case admitNewProc:
              cout << "[  admit]\t";
              break;
            case handleInterrupt:
              cout << "[ inrtpt]\t";
              break;
            case beginRun:
              cout << "[  begin]\t";
              break;
            case continueRun:
              cout << "[contRun]\t";
              break;
            case ioRequest:
              cout << "[  ioReq]\t";
              break;
            case complete:
              cout << "[ finish]\t";
              break;
            case noAct:
              cout << "[*noAct*]\t";
              break;
        }

        // You may wish to use a second vector of processes (you don't need to, but you can)
        printProcessStates(processList); // change processList to another vector of processes if desired
        this_thread::sleep_for(chrono::milliseconds(sleepDuration));
    }

    return 0;
}
