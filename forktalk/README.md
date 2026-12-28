Note:
c programs in here come from the OSTEP book
https://pages.cs.wisc.edu/~remzi/OSTEP/cpu-api.pdf
their original names are kept, but rfa which stands for "RF annotated" are kept.

I'd rate Linux's ability to fork processes as being very important to the system.

In my early days when I came across it, it seemed like some special magic, some special sauce that made UNix type systems
so clever and, above all, useful. It was well known that Windows didn't have it, or that it required too much jumping through hoops.

I'm just revisiting it now, so it isn't so secret anymore. Rather that start with some code I'm going to try and describe it:

Now I'd better preipend by saying that fork() is paired with the exec() call, but it can live on its own. If you devise a simple C program that calls fork() what is does is
to launch a near-copy of itself as a separate process, so it appears to be the same program running twice. Now Unix is said to fork processes cheaply,
and perhaps you can see that a near-copy of itself is the easiest and therefore cheapest option. The system was responsible for launching the original program
so asking it to do so again holds well as being the easiest option. After all it clearly has the right information for doing it.

Sometimes this is seen as confusing, but it shouldn't be. AS mentioned exec() usually comes in then, and that's where you see the "hackiness" as exec() allows you to have that second process
do something else rather than just be the same program, and that is the common pairing. So the fact that fork() more or less copies itself can be said to not be hugely useful. Why have a second process
doing the same thing as the first? The true answer is: so that exec() can come into play and do something different.

now fork() is pretty old now and in 2019 Baumann et al published "a fork int he road" which complains of the lack of security in fork(). It starts liek this:

The received wisdom suggests that Unix’s unusual combination of fork() and exec() for process creation was an inspired design.

Well "received wisdom", I have already delved into that myself actually, but I'm not sure if the "inspired design" phrase holds water. I would favour "inspired" alright,
but "design"? That ignores the inherent hackiness I mentioned above. IN ant it's too easy nowaday to find old tools taht don't hold up to the hostile environment of the internet.

So using the OSTEP book, you can make and run the p1rfa.c program, which I have improved to make it clearer what is going on.

Having done, that you might expect to run exec() in the next exercise, but that will have to wait, because we want to deal with the lack of predictability in the order
of the output. And the way to deal with that is have hte parent wait() for the child to finish.
