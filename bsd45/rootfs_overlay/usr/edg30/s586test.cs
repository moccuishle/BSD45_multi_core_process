using System;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;

class S586Safe : SafeHandle
{
    public S586Safe() : base(IntPtr.Zero, true) { }
    public override bool IsInvalid
    {
        get { return handle == IntPtr.Zero || handle == new IntPtr(-1); }
    }
    protected override bool ReleaseHandle() { return true; }
}

[StructLayout(LayoutKind.Sequential, CharSet = CharSet.Auto)]
class S586Wfd
{
    public int attr;
    public int c1, c2, a1, a2, w1, w2, sizeHigh, sizeLow, res0, res1;
    [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 260)]
    public string cFileName;
    [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 14)]
    public string cAlternateFileName;
}

class S586Test
{
    static int pass = 0;
    static int fail = 0;

    static void Check(string name, bool ok)
    {
        if (ok) { pass++; Console.WriteLine("PASS " + name); }
        else { fail++; Console.WriteLine("FAIL " + name); }
    }

    [DllImport("librotor_pal.so", EntryPoint = "FindFirstFile", CharSet = CharSet.Auto, SetLastError = true)]
    static extern S586Safe FindFirstFileSafe(string path, [In, Out] S586Wfd data);

    [DllImport("librotor_pal.so", EntryPoint = "FindNextFile", CharSet = CharSet.Auto, SetLastError = true)]
    static extern bool FindNextFileSafe(S586Safe h, [In, Out] S586Wfd data);

    [DllImport("librotor_pal.so", EntryPoint = "FindClose")]
    static extern bool FindCloseRaw(IntPtr h);

    [DllImport("librotor_pal.so", EntryPoint = "FindFirstFile", CharSet = CharSet.Auto, SetLastError = true)]
    static extern IntPtr FindFirstFilePtr(string path, [In, Out] S586Wfd data);

    [DllImport("librotor_pal.so", EntryPoint = "FindNextFile", CharSet = CharSet.Auto, SetLastError = true)]
    static extern bool FindNextFilePtr(IntPtr h, [In, Out] S586Wfd data);

    static void TestSafeHandleClassPInvoke()
    {
        string dir = "/mnt/tmp";
        S586Wfd w = new S586Wfd();
        S586Safe h = FindFirstFileSafe(dir + "/*", w);
        int err = Marshal.GetLastWin32Error();
        Check("pinv.safe_first", !h.IsInvalid && err == 0 && w.attr != 0 && w.cFileName != null && w.cFileName.Length > 0);
        int safeCount = 1;
        S586Wfd wn = new S586Wfd();
        while (!h.IsInvalid && FindNextFileSafe(h, wn)) safeCount++;
        if (!h.IsInvalid) h.Dispose();

        S586Wfd wp = new S586Wfd();
        IntPtr hp = FindFirstFilePtr(dir + "/*", wp);
        int perr = Marshal.GetLastWin32Error();
        bool ptrOk = hp != IntPtr.Zero && hp != new IntPtr(-1) && perr == 0 && wp.attr != 0;
        int ptrCount = 1;
        S586Wfd wpn = new S586Wfd();
        if (ptrOk) while (FindNextFilePtr(hp, wpn)) ptrCount++;
        if (ptrOk) FindCloseRaw(hp);
        Check("pinv.ptr_first", ptrOk);
        Check("pinv.safe_ptr_counts", safeCount == ptrCount && safeCount >= 1);
    }

    static bool HasName(string[] arr, string name)
    {
        for (int i = 0; i < arr.Length; i++)
            if (Path.GetFileName(arr[i]) == name) return true;
        return false;
    }

    static void TestDirectoryBcl()
    {
        string root = "/mnt/tmp/s586_dir";
        if (Directory.Exists(root)) Directory.Delete(root, true);
        Directory.CreateDirectory(root);
        Directory.CreateDirectory(root + "/sub1");
        Directory.CreateDirectory(root + "/sub2");
        File.WriteAllText(root + "/a.txt", "a");
        File.WriteAllText(root + "/b.txt", "b");
        File.WriteAllText(root + "/c.log", "c");

        string[] all = Directory.GetFiles(root);
        Check("bcl.getfiles_count", all != null && all.Length == 3);
        Check("bcl.getfiles_names", all != null && all.Length == 3 &&
              HasName(all, "a.txt") && HasName(all, "b.txt") && HasName(all, "c.log"));
        string[] txt = Directory.GetFiles(root, "*.txt");
        Check("bcl.getfiles_pattern", txt != null && txt.Length == 2 &&
              HasName(txt, "a.txt") && HasName(txt, "b.txt"));
        string[] log = Directory.GetFiles(root, "*.log");
        Check("bcl.getfiles_pattern1", log != null && log.Length == 1 && HasName(log, "c.log"));
        string[] dirs = Directory.GetDirectories(root);
        Check("bcl.getdirs_count", dirs != null && dirs.Length == 2 &&
              HasName(dirs, "sub1") && HasName(dirs, "sub2"));
        string[] entries = Directory.GetFileSystemEntries(root);
        Check("bcl.getentries_count", entries != null && entries.Length == 5);
        Check("bcl.exists_sub", Directory.Exists(root + "/sub1") && !Directory.Exists(root + "/sub3"));
        FileInfo fi = new FileInfo(root + "/a.txt");
        Check("bcl.fileinfo_len", fi.Exists && fi.Length == 1);
        string[] empty = Directory.GetFiles(root, "*.nomatch");
        Check("bcl.getfiles_empty", empty != null && empty.Length == 0);
        Directory.Delete(root, true);
        Check("bcl.delete_tree", !Directory.Exists(root));
    }

    static void Main()
    {
        Console.WriteLine("S586TEST start");
        TestSafeHandleClassPInvoke();
        TestDirectoryBcl();
        Console.WriteLine("S586TEST done pass=" + pass + " fail=" + fail);
    }
}
