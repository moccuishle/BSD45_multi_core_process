using System;

class T2
{
    static int pass = 0;
    static void Check(string name, bool ok)
    {
        if (ok) { pass++; Console.WriteLine("PASS " + name); }
        else { Console.WriteLine("FAIL " + name); }
    }

    static void Main()
    {
        Console.WriteLine("T2 start");
        Check("plain", true);
        Check("abs", Math.Abs(-3.5) == 3.5);
        Console.WriteLine("sin0=" + Math.Sin(0.0));
        Check("sin0", Math.Abs(Math.Sin(0.0)) < 1e-12);
        Console.WriteLine("cos0=" + Math.Cos(0.0));
        Check("cos0", Math.Cos(0.0) == 1.0);
        Console.WriteLine("sin_pi2=" + Math.Sin(Math.PI / 2.0));
        Console.WriteLine("cos_pi=" + Math.Cos(Math.PI));
        Console.WriteLine("tan_q=" + Math.Tan(Math.PI / 4.0));
        Check("sin_pi2", Math.Abs(Math.Sin(Math.PI / 2.0) - 1.0) < 1e-12);
        Check("cos_pi", Math.Abs(Math.Cos(Math.PI) + 1.0) < 1e-12);
        Console.WriteLine("T2 done " + pass);
    }
}
