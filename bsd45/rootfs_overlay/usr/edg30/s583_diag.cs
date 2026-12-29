using System;
using System.Threading;
class D
{
    static void Main()
    {
        Console.WriteLine("d15 start");
        object o = new object();
        lock (o) { Console.WriteLine("in empty lock"); }
        Console.WriteLine("after empty lock");
        DateTime t0 = DateTime.UtcNow;
        lock (o)
        {
            Console.WriteLine("before wait");
            bool r = Monitor.Wait(o, 150);
            Console.WriteLine("waited r=" + r);
        }
        Console.WriteLine("after wait lock");
        Monitor.Enter(o);
        Console.WriteLine("entered");
        Monitor.Exit(o);
        Console.WriteLine("exited");
        Console.WriteLine("d15 done");
    }
}
