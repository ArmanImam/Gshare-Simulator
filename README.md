**Overview:**
This project will simulate a global branch predictor, specifically the gshare branch predictor. 

**Inputs to Simulator:**
 ```
 ./sim gshare <M> <N> <Trace_File>
```
  1) M parameter = The number of PC bits used to index the gshare table.
  2) N parameter = The number of bits in the global branch history (GBH) register
  3) Trace_File = The trace file name along with its extension.

**Outputs to Simulator:**
```
<M> <N> <Misprediction Ratio>
```
  1) M parameter = The number of PC bits used to index the gshare table.
  2) N parameter = The number of bits in the global branch history (GBH) register
  3) Misprediction Ratio = (Number of mispredictions / Total Count)


**Main File:**
sim.c          

**Trace Files:**
gobmk_trace.txt, 
mcf_trace.txt
