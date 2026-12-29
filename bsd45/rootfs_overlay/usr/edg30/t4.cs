using System;

class T4
{
    static int pass = 0;
    static void Check(string name, bool ok)
    {
        if (ok) { pass++; Console.WriteLine("OK:" + name); }
        else { Console.WriteLine("NO:" + name); }
    }

    static void Main()
    {
        Console.WriteLine("T4 start");
        Check("one", true);
        Check("two", true);
        double a = Math.Abs(-3.5);
        Console.WriteLine("a computed");
        Check("three", a == 3.5);
        Check("four", true);
        double b = Math.Sin(0.0);
        Console.WriteLine("b computed");
        Check("five", b == 0.0);
        Check("six", true);
        double c = 1.5;
        double d = c + 0.25;
        Console.WriteLine("d computed");
        Check("seven", d == 1.75);
        Check("eight", true);
        Console.WriteLine("T4 done pass=" + pass);
    }
}
