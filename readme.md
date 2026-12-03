# sebs advent of code 2026
<sup><sub>aka: a cool christmas codescapade<sub><sup>

for advent of code this year, we're challenging ourselves to complete every day (or as far as we get lol) in pure ansi c!

some of this c code may be a little uggo or unorthodox... so proceed at your own risk (if you dare >:3)

## day 1
> oh noes! santas lil helpers borked their inventory management system, and its up to you to help them!

to start, day 1 was a fairly simple task, count how many times each id repeats given a file with each id on it's own line, and multiply the top 3 most common ids together.
so to spice things up we used a linked list to gather and count all of the ids!
for part 2 the 3 least common ids were to be multiplied, an easy peasy modification to make :3

a basic outline of our solution is as follows:
1. for each line in `input.txt` search a linked list by checking the id, if it is found increment the counter and mark it as found, otherwise check the next pointer in the linked list, breaking if it is null. if the id was not found, create the next element of the linked list, setting the id and initializing count to 1.
2. traverse the linked list and compare id counts to an array of 3 most/least common ids. if an id is larger/smaller (depending on if most or least common is desired), move the lower members of the array by one index to make room for the newly found more/less common id.
3. multiply!
4. last but not least, don't forget to clean up after

## day 2
> brrr, it's cold... or is that the sound of robots?!?

day 2 was all about robots moving along colored waypoints according to an input program todays part 2 was more interesting than yesterdays part 2 to be honest >.< the goal of day 2 was to find the distance traveled by the robot given a program and then maximize the distance traveled by rearranging the program. the elves clever trick of sorting each instruction by distance (r=6, v=5, b=4, etc...) made it easy to solve.

our approach to todays problem was:
1. iterate over each instruction of the input program.
2. while the instruction is not equal to a point in the waypoints string increment distance, wrapping around the waypoint string with modulo of the waypoints string size.
3. now you have the distance for a given program!

then part 2 involved:
1. create an array of counts of each waypoint.
2. for each instruction of the input program, iterate over each character the waypoints string and when there is a match, increment the respective counter for that waypoint.
3. using a string of waypoint characters organized by distance greatest to least, repeat each waypoint by their count in the original program.
