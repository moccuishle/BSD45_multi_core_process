using System;

class D2
{
    static int pass = 0;
    static void C(string n, bool ok)
    {
        if (ok) { pass++; Console.WriteLine("OK:" + n); }
        else { Console.WriteLine("NO:" + n); }
    }

    static void Main()
    {
        Console.WriteLine("D2 start");
        long x = 5;
        long y = 5;
        C("i8_local", x == y);
        C("i8_const", 0x3FF0000000000000L == 0x3FF0000000000000L);
        C("i8_const2", 5L == 5L);

        C("cc_1", 1.0 == 1.0);
        C("cc_05", 0.5 == 0.5);
        C("cc_175", 1.75 == 1.75);
        C("cc_2", 2.0 == 2.0);
        C("cc_3", 3.0 == 3.0);

        double c = 1.0;
        double h = 0.5;
        double u = 1.75;
        double t = 2.0;
        double th = 3.0;
        C("v1", c == 1.0);
        C("v05", h == 0.5);
        C("v175", u == 1.75);
        C("v2", t == 2.0);
        C("v3", th == 3.0);

        C("add_11", (c + c) == 2.0);
        C("add_hh", (h + h) == 1.0);
        C("add_cc", (c + c) == t);
        C("add_15_025", (1.5 + 0.25) == 1.75);
        double one5 = 1.5;
        double q = 0.25;
        C("add_v", (one5 + q) == 1.75);
        C("add_v2", (one5 + q) == u);
        C("mul_15_2", (one5 * 2.0) == 3.0);
        C("mul_v", (one5 * t) == 3.0);
        C("sub_v", (one5 - h) == 1.0);
        C("div_v", (one5 / h) == 3.0);

        C("bits2d_1", BitConverter.Int64BitsToDouble(0x3FF0000000000000L) == 1.0);
        C("bits2d_15", BitConverter.Int64BitsToDouble(0x3FF8000000000000L) == 1.5);
        C("bits2d_05", BitConverter.Int64BitsToDouble(0x3FE0000000000000L) == 0.5);
        long bx = BitConverter.DoubleToInt64Bits(1.0);
        C("d2b_1_hi", (bx >> 32) == 0x3FF00000L);
        C("d2b_1_lo", (bx & 0xFFFFFFFFL) == 0);
        C("d2b_1", bx == 0x3FF0000000000000L);

        Console.WriteLine("D2 done pass=" + pass);
    }
}
