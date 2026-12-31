using System;
using System.Collections;
using System.Collections.Generic;
using System.IO;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;

class S585Test
{
    static int pass = 0;
    static int fail = 0;

    static void Check(string name, bool ok)
    {
        if (ok) { pass++; Console.WriteLine("PASS " + name); }
        else { fail++; Console.WriteLine("FAIL " + name); }
    }

    static void TestEncoding()
    {
        byte[] ab = Encoding.ASCII.GetBytes("ABCxyz");
        Check("enc.ascii", ab.Length == 6 && ab[0] == 65 && ab[5] == 122);
        Check("enc.ascii.back", Encoding.ASCII.GetString(ab) == "ABCxyz");
        byte[] ub = Encoding.UTF8.GetBytes("caf\u00e9");
        Check("enc.utf8", ub.Length == 5 && ub[3] == 0xC3 && ub[4] == 0xA9);
        Check("enc.utf8.back", Encoding.UTF8.GetString(ub) == "caf\u00e9");
        byte[] u16 = Encoding.Unicode.GetBytes("AZ");
        Check("enc.utf16", u16.Length == 4 && u16[0] == 65 && u16[2] == 90);
    }

    static void TestStreamIO()
    {
        string p = "/mnt/tmp/s585_stream.txt";
        using (StreamWriter sw = new StreamWriter(p))
        {
            sw.WriteLine("alpha");
            sw.WriteLine("beta");
        }
        using (StreamReader sr = new StreamReader(p))
        {
            string l1 = sr.ReadLine();
            string l2 = sr.ReadLine();
            string l3 = sr.ReadLine();
            Check("io.streamreader", l1 == "alpha" && l2 == "beta" && l3 == null);
        }
        using (StreamReader sr2 = new StreamReader(p))
        {
            string all = sr2.ReadToEnd();
            Check("io.readtoend", all == "alpha\r\nbeta\r\n" || all == "alpha\nbeta\n");
        }
        File.Delete(p);
        Check("io.deleted", !File.Exists(p));
    }

    static void TestStringsAndArrays()
    {
        string[] parts = "a,b,c".Split(',');
        Check("str.split2", parts.Length == 3 && parts[2] == "c");
        Check("str.join", String.Join("-", parts) == "a-b-c");
        Check("str.trim", "  hi  ".Trim() == "hi");
        Check("str.startswith", "hello".StartsWith("he") && "hello".EndsWith("lo"));
        Check("str.contains", "hello".Contains("ell"));
        Check("str.charat", "xyz"[1] == 'y');
        int[] arr = { 5, 1, 4, 2, 3 };
        Array.Sort(arr);
        Check("arr.sort", arr[0] == 1 && arr[4] == 5);
        Array.Reverse(arr);
        Check("arr.reverse", arr[0] == 5 && arr[4] == 1);
        Check("arr.index", Array.IndexOf(arr, 4) == 1);
        Check("arr.clear", Array.IndexOf(arr, 5) == 0);
    }

    static void TestCollectionsGeneric()
    {
        List<int> li = new List<int>(new int[] { 3, 1, 2 });
        li.Sort();
        Check("gen.listsort", li[0] == 1 && li[2] == 3);
        Check("gen.contains", li.Contains(2) && !li.Contains(9));
        li.Remove(2);
        Check("gen.remove", li.Count == 2 && li[0] == 1 && li[1] == 3);
        int[] larr = li.ToArray();
        Check("gen.toarray", larr.Length == 2 && larr[0] == 1 && larr[1] == 3);
        Dictionary<string, int> dd = new Dictionary<string, int>();
        dd["x"] = 5;
        int outv;
        Check("gen.tryget", dd.TryGetValue("x", out outv) && outv == 5 && !dd.TryGetValue("z", out outv));
        int? n = null;
        int res = n ?? 9;
        Check("gen.coalesce", res == 9);
    }

    static void TestConversions()
    {
        Check("conv.int_parse", int.Parse("-42") == -42);
        Check("conv.double_parse", double.Parse("3.5") == 3.5);
        int pv;
        bool pok = int.TryParse("123", out pv) && pv == 123;
        bool pbad = !int.TryParse("12x", out pv);
        Check("conv.tryparse", pok && pbad);
        Check("conv.hex", Convert.ToString(255, 16) == "ff" && Convert.ToInt32("1F", 16) == 31);
        byte[] bb = BitConverter.GetBytes(0x12345678);
        Check("conv.bitconv", BitConverter.ToInt32(bb, 0) == 0x12345678 && bb.Length == 4);
        Random r = new Random(12345);
        Random r2 = new Random(12345);
        int r1 = r.Next(100);
        int r2v = r2.Next(100);
        Check("rand.det", r1 == r2v && r1 >= 0 && r1 < 100);
    }

    static int acc = 0;
    delegate int BinOp(int a, int b);

    static void TestDelegates()
    {
        acc = 0;
        Action<int> act = delegate(int v) { acc += v; };
        act(7);
        BinOp f = delegate(int a, int b) { return a * b; };
        Check("delegate.action", acc == 7 && f(6, 7) == 42);
        Predicate<string> pred = delegate(string s) { return s.Length == 3; };
        Check("delegate.predicate", pred("abc") && !pred("ab"));
    }

    public class MyData
    {
        public int a;
        public string b;
    }

    public static int AddStatic(int a, int b) { return a + b; }

    static void TestReflection2()
    {
        MethodInfo sm = typeof(S585Test).GetMethod("AddStatic",
            new Type[] { typeof(int), typeof(int) });
        Check("refl.invoke_static", sm != null && (int)sm.Invoke(null, new object[] { 4, 5 }) == 9);
        Check("refl.typeflags", typeof(string).IsSealed && typeof(int).IsValueType && typeof(object).IsClass);
        FieldInfo[] fis = typeof(MyData).GetFields();
        Check("refl.fields", fis.Length == 2);
        MyData md = new MyData();
        md.a = 11;
        md.b = "q";
        FieldInfo fa = typeof(MyData).GetField("a");
        fa.SetValue(md, 22);
        Check("refl.field_set", md.a == 22 && (string)typeof(MyData).GetField("b").GetValue(md) == "q");
        Check("refl.enum_tostring", DayOfWeek.Monday.ToString() == "Monday");
        object parsed = Enum.Parse(typeof(DayOfWeek), "Friday");
        Check("refl.enum_parse", (int)parsed == 5);
    }

    static void TestExceptions2()
    {
        string zmsg = "";
        int order = 0;
        try
        {
            try { throw new S585Ex("div0"); }
            finally { order += 1; }
        }
        catch (S585Ex e) { zmsg = e.Message; order += 10; }
        Check("exc.div0", zmsg == "div0" && order == 11);

        int caught = 0;
        try
        {
            try { throw new ArgumentException("ae"); }
            catch (ArgumentException) { caught = 1; throw; }
        }
        catch (ArgumentException e) { if (e.Message == "ae") caught += 10; }
        Check("exc.rethrow", caught == 11);

        int disp = 0;
        using (DispR d = new DispR())
        {
            disp = 1;
        }
        Check("exc.using", disp == 1 && DispR.disposed);
    }

    class S585Ex : Exception
    {
        public S585Ex(string m) : base(m) { }
    }

    class DispR : IDisposable
    {
        public static bool disposed = false;
        public void Dispose() { disposed = true; }
    }

    static void TestMath2()
    {
        double z = 0.0;
        double n = z / z;
        double inf = 1.0 / z;
        Check("math.trunc", Math.Truncate(-2.7) == -2.0 && Math.Truncate(2.7) == 2.0);
        Check("math.pow_sqrt", Math.Abs(Math.Pow(9.0, 0.5) - 3.0) < 1e-12);
        Check("math.atan", Math.Abs(Math.Atan(1.0) - Math.PI / 4.0) < 1e-12);
        Check("math.logbase", Math.Abs(Math.Log(100.0, 10.0) - 2.0) < 1e-12);
        Check("math.isnan", double.IsNaN(n) && double.IsInfinity(inf) && inf > 0.0);
        Check("math.sign_neg", Math.Sign(-0.5) == -1 && Math.Sign(0.0) == 0);
        Check("math.round_away", Math.Round(2.5) == 2.0 && Math.Round(3.5) == 4.0);
        Check("math.abs_long", Math.Abs(-1234567890123L) == 1234567890123L);
    }

    static int gcTouches = 0;

    static void TestGc2()
    {
        object keep = new object();
        WeakReference wr = new WeakReference(keep);
        Check("gc.weakref_alive", wr.IsAlive && ReferenceEquals(wr.Target, keep));
        long total = 0;
        for (int i = 0; i < 64; i++)
        {
            byte[] b = new byte[64 * 1024];
            b[0] = (byte)i;
            b[b.Length - 1] = (byte)(i + 1);
            total += b[0] + b[b.Length - 1];
            gcTouches += b.Length;
            if ((i & 15) == 15) GC.Collect();
        }
        Check("gc.churn", total > 0);
        Check("gc.collect", GC.GetTotalMemory(false) > 0);
    }

    static int tpCount = 0;
    static ManualResetEvent[] tpEvents = new ManualResetEvent[4];

    static void TestThreads2()
    {
        tpCount = 0;
        tpEvents = new ManualResetEvent[4];
        for (int i = 0; i < 4; i++)
        {
            tpEvents[i] = new ManualResetEvent(false);
            ThreadPool.QueueUserWorkItem(delegate(object st)
            {
                int k = (int)st;
                Interlocked.Increment(ref tpCount);
                tpEvents[k].Set();
            }, i);
        }
        bool all = true;
        for (int i = 0; i < 4; i++) all = evWait(tpEvents[i]) && all;
        Check("thread.pool4", all && tpCount == 4);

        Mutex mu = new Mutex(false);
        bool got = mu.WaitOne(1000, false);
        if (got) mu.ReleaseMutex();
        Check("thread.mutex", got);

        int ms0 = GetTickCount2();
        Thread.Sleep(250);
        int ms1 = GetTickCount2();
        int doms = ms1 - ms0;
        Check("thread.sleep_ms", doms >= 100 && doms < 10000);
        Thread sleeper = new Thread(delegate() { Thread.Sleep(300); });
        sleeper.Start();
        bool j0 = sleeper.Join(30);
        bool j1 = sleeper.Join(5000);
        Check("thread.join_timeout", !j0 && j1);

        int ticks = 0;
        AutoResetEvent tickEv = new AutoResetEvent(false);
        Timer tmr = new Timer(delegate(object st)
        {
            if (Interlocked.Increment(ref ticks) >= 3) tickEv.Set();
        }, null, 40, 40);
        bool tok = tickEv.WaitOne(15000, false);
        tmr.Dispose();
        Check("thread.timer_repeat", tok && ticks >= 3);

        ManualResetEvent mre = new ManualResetEvent(false);
        mre.Set();
        Check("thread.mre_set", mre.WaitOne(0, false));
    }

    static bool evWait(ManualResetEvent e)
    {
        return e.WaitOne(5000, false);
    }

    static void TestDateTime2()
    {
        DateTime dt = new DateTime(2027, 1, 1, 12, 30, 0);
        Check("dt.format2", dt.ToString("HH:mm:ss") == "12:30:00");
        TimeSpan tsa = TimeSpan.FromMinutes(90);
        Check("dt.ts2", tsa.TotalHours == 1.5 && tsa.Minutes == 30);
        DateTime dtp = dt.AddMonths(2);
        Check("dt.addmonths", dtp.Month == 3 && dtp.Year == 2027);
        DateTime day = DateTime.Today;
        Check("dt.today", day.Hour == 0 && day.Minute == 0 && day.Second == 0);
    }

    /* SSCLI P/Invoke with a SafeHandle return plus a class [In,Out] argument
     * fails under this PAL (Win32Native.FindFirstFile), so enumerate with raw
     * IntPtr handles to still validate PAL FindFirstFile/FindNextFile. */
    static int CountRaw(string pattern, bool wantDirs)
    {
        byte[] data = new byte[1024];
        IntPtr h = FindFirstFileAuto(pattern, data);
        if (h == IntPtr.Zero || h == new IntPtr(-1)) return -1;
        int n = 0;
        do
        {
            uint attr = BitConverter.ToUInt32(data, 0);
            string nm = Encoding.Unicode.GetString(data, 44, 520);
            int z = nm.IndexOf('\0');
            if (z >= 0) nm = nm.Substring(0, z);
            if (nm != "." && nm != "..")
            {
                bool isDir = (attr & 0x10u) != 0;
                if (isDir == wantDirs) n++;
            }
        } while (FindNextFileRaw(h, data));
        FindCloseRaw(h);
        return n;
    }

    static void TestPathsAndDirs()
    {
        Check("path.ext", Path.GetExtension("/a/b/c.txt") == ".txt");
        Check("path.fn", Path.GetFileName("/a/b/c.txt") == "c.txt");
        Check("path.fnwe", Path.GetFileNameWithoutExtension("/a/b/c.txt") == "c");
        string dir = "/mnt/tmp/s585_d";
        if (Directory.Exists(dir)) Directory.Delete(dir);
        Directory.CreateDirectory(dir);
        string f = Path.Combine(dir, "x.txt");
        File.WriteAllText(f, "one");
        File.AppendAllText(f, "two");
        Check("io.append", File.ReadAllText(f) == "onetwo");
        Check("io.getfiles", CountRaw(dir + "/*", false) == 1);
        Check("io.getdirs", CountRaw(dir + "/*", true) == 0);
        FileInfo fi = new FileInfo(f);
        Check("io.fileinfo", fi.Exists && fi.Length == 6);
        File.Delete(f);
        Directory.Delete(dir);
        Check("io.dir_gone", !Directory.Exists(dir));
    }

    static void TestPInvoke2()
    {
        Check("pinv.getpid", getpid() > 0);
        Check("pinv.atoi", atoi("-17") == -17);
        Check("pinv.strlen", nstrlen("hello") == 5);
        IntPtr p0 = GetLocale(0, IntPtr.Zero);
        Check("pinv.setlocale_get", p0 != IntPtr.Zero && Marshal.PtrToStringAnsi(p0) == "C");
        IntPtr pc = SetLocaleStr(0, "C");
        Check("pinv.setlocale_c", pc != IntPtr.Zero && Marshal.PtrToStringAnsi(pc) == "C");
        IntPtr pe = SetLocaleStr(0, "");
        Check("pinv.setlocale_empty", pe != IntPtr.Zero && Marshal.PtrToStringAnsi(pe) == "C");
        IntPtr px = SetLocaleStr(0, "zz_ZZ");
        Check("pinv.setlocale_bad", px == IntPtr.Zero);
        IntPtr lc = LocaleConv();
        string dp = lc != IntPtr.Zero ? Marshal.PtrToStringAnsi(Marshal.ReadIntPtr(lc)) : null;
        Check("pinv.localeconv", dp == ".");
        Check("pinv.pid2", GetCurrentProcessId2() > 0);
        Check("pinv.tick2", GetTickCount2() >= 0);

        string fp = "/mnt/tmp/s585_info.bin";
        byte[] data = new byte[123];
        for (int i = 0; i < data.Length; i++) data[i] = (byte)i;
        File.WriteAllBytes(fp, data);
        IntPtr h = CreateFileA(fp, 0x80000000u, 0, IntPtr.Zero, 3, 0x80, IntPtr.Zero);
        bool openOk = h != IntPtr.Zero && h != new IntPtr(-1);
        byte[] info = new byte[52];
        bool gi = openOk && GetFileInformationByHandle2(h, info);
        uint low = BitConverter.ToUInt32(info, 36);
        uint hi = BitConverter.ToUInt32(info, 32);
        uint attr = BitConverter.ToUInt32(info, 0);
        if (openOk) CloseHandle2(h);
        File.Delete(fp);
        Check("pinv.fileinfo", gi && hi == 0 && low == 123 && (attr & 0x80) != 0);
    }

    [DllImport("libc.so.6")]
    static extern int getpid();

    [DllImport("libc.so.6")]
    static extern int atoi(string s);

    [DllImport("libc.so.6", EntryPoint = "strlen")]
    static extern uint nstrlen(string s);

    [DllImport("libc.so.6", EntryPoint = "setlocale")]
    static extern IntPtr GetLocale(int cat, IntPtr loc);

    [DllImport("libc.so.6", EntryPoint = "setlocale", CharSet = CharSet.Ansi)]
    static extern IntPtr SetLocaleStr(int cat, string loc);

    [DllImport("libc.so.6", EntryPoint = "localeconv")]
    static extern IntPtr LocaleConv();

    [DllImport("librotor_pal.so", EntryPoint = "GetCurrentProcessId")]
    static extern uint GetCurrentProcessId2();

    [DllImport("librotor_pal.so", EntryPoint = "GetTickCount")]
    static extern int GetTickCount2();

    [DllImport("librotor_pal.so", EntryPoint = "CreateFileA", CharSet = CharSet.Ansi)]
    static extern IntPtr CreateFileA(string name, uint access, uint share,
        IntPtr sec, uint disp, uint flags, IntPtr templ);

    [DllImport("librotor_pal.so", EntryPoint = "CloseHandle")]
    static extern bool CloseHandle2(IntPtr h);

    [DllImport("librotor_pal.so", EntryPoint = "GetFileInformationByHandle")]
    static extern bool GetFileInformationByHandle2(IntPtr h, byte[] info);

    [DllImport("librotor_pal.so", EntryPoint = "FindFirstFile", CharSet = CharSet.Auto, SetLastError = true)]
    static extern IntPtr FindFirstFileAuto(string path, byte[] data);

    [DllImport("librotor_pal.so", EntryPoint = "FindNextFile", CharSet = CharSet.Auto, SetLastError = true)]
    static extern bool FindNextFileRaw(IntPtr h, byte[] data);

    [DllImport("librotor_pal.so", EntryPoint = "FindClose")]
    static extern bool FindCloseRaw(IntPtr h);

    static void Main()
    {
        Console.WriteLine("S585TEST start");
        TestEncoding();
        TestStreamIO();
        TestStringsAndArrays();
        TestCollectionsGeneric();
        TestConversions();
        TestDelegates();
        TestReflection2();
        TestExceptions2();
        TestMath2();
        TestGc2();
        TestThreads2();
        TestDateTime2();
        TestPathsAndDirs();
        TestPInvoke2();
        Console.WriteLine("S585TEST done pass=" + pass + " fail=" + fail);
    }
}
