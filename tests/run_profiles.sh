#!/bin/bash
./sjf_sched complex_light.conf > complex_light.txt
./sjf_sched interactive_light.conf > interactive_light.txt
./sjf_sched non_interactive_light.conf > noninteractive_light.txt
./sjf_sched forked_light.conf > forked_light.txt
./sjf_sched starvation_light.conf > starvation_light.txt
./sjf_sched complex_medium.conf > complex_medium.txt
./sjf_sched interactive_medium.conf > interactive_medium.txt
./sjf_sched non_interactive_medium.conf > noninteractive_medium.txt
./sjf_sched forked_medium.conf > forked_medium.txt
./sjf_sched starvation_medium.conf > starvation_medium.txt
./sjf_sched complex_heavy.conf > complex_heavy.txt
./sjf_sched interactive_heavy.conf > interactive_heavy.txt
./sjf_sched non_interactive_heavy.conf > noninteractive_heavy.txt
./sjf_sched forked_heavy.conf > forked_heavy.txt
./sjf_sched starvation_heavy.conf > starvation_heavy.txt

echo "$$$$$OK$$$$$"