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
