// BC-250 / 39v5 consolidated. This installer only replaces one registered x86 DLL.
// Compile as x64 using the release workflow. No registry writes or policy changes.
using System;
using System.IO;
using System.Diagnostics;
using System.Collections.Generic;
using System.Security.Cryptography;
using System.Text;
using Microsoft.Win32;

static class Setup {
    const string Name="amdgpu_wddm_d3d1232.dll";
    const string Candidate="__CANDIDATE_SHA__";
    const string R1="1a5442a5531c473454e7ad1c5f00c255d06b294c1bc29e20ee573e43ee93377a";
    const string Stock="ad1e71c9ebd67e9e66551cb23af69ea3a9cabde906f77da65e199f775aa14efa";
    static readonly string Desktop=Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory);
    static readonly string Root=Path.Combine(Desktop,"BC250-39v5-consolidated-backups");
    static string Hash(string f) {
        using(var s=File.OpenRead(f)) using(var a=SHA256.Create())
            return BitConverter.ToString(a.ComputeHash(s)).Replace("-","").ToLowerInvariant();
    }
    static void Need(bool b,string msg) {if(!b) throw new Exception(msg);}
    static string Label(string h) {return h==Stock?"39v5 stock":h==R1?"39v5 R1":h==Candidate?"39v5 consolidated":"other 39v5 DLL";}
    static void Match(string file,string h){Need(Hash(file)==h,"SHA256 mismatch: "+file);}
    static string Target() {
        var found=new HashSet<string>(StringComparer.OrdinalIgnoreCase);
        string store=Path.Combine(Environment.SystemDirectory,@"DriverStore\FileRepository");
        using(var key=Registry.LocalMachine.OpenSubKey(@"SYSTEM\CurrentControlSet\Control\Class\{4d36e968-e325-11ce-bfc1-08002be10318}",false)){
            Need(key!=null,"No display class.");
            foreach(var n in key.GetSubKeyNames()){
                int id;
                if(n.Length!=4 || !int.TryParse(n,out id))continue;
                using(var k=key.OpenSubKey(n,false)){
                    if(k==null)continue;
                    var entries=k.GetValue("UserModeDriverNameWow") as string[];
                    if(entries==null)continue;
                    foreach(var entry in entries){
                        if(!entry.EndsWith(@"\wow64\d3d12\"+Name,StringComparison.OrdinalIgnoreCase))continue;
                        string p=Path.GetFullPath(Environment.ExpandEnvironmentVariables(entry));
                        if(!File.Exists(p))continue;
                        string pkg=Directory.GetParent(Path.GetDirectoryName(p)).Parent.FullName;
                        if(!String.Equals(Path.GetDirectoryName(pkg),store,StringComparison.OrdinalIgnoreCase) ||
                            !Path.GetFileName(pkg).StartsWith("bc250kmd.inf_amd64_",StringComparison.OrdinalIgnoreCase)) continue;
                        for(string f=p;!String.Equals(f,store,StringComparison.OrdinalIgnoreCase);f=Path.GetDirectoryName(f))
                            Need((File.GetAttributes(f)&FileAttributes.ReparsePoint)==0,"Unexpected link: "+f);
                        found.Add(p);
                    }
                }
            }
        }
        Need(found.Count==1,"Need one registered BC250 x86 UMD. Found "+found.Count);
        foreach(string file in found)return file;
        throw new Exception("UMD not found");
    }
    static void Peers(string dest){
        string dir=Path.GetDirectoryName(dest);
        Match(Path.Combine(dir,"amdgpu_wddm_vkd3d32.dll"),"5883058b3f7b12f2d2f643a7526b52524467121d8d82cc8c6e9a35e1a78389b8");
        Match(Path.Combine(dir,"amdgpu_wddm_radv_d3d1232.dll"),"c2c5abba8b90bc133c8573b27ee2ea4c858621644f30968339e89ca7d48dcfb1");
        Match(Path.Combine(dir,@"..\..\d3d12\amdgpu_wddm_d3d12.dll"),"72ddbb227f0273bbb8c2952faacf4b290f41381537979fb0c72f71193428aa74");
    }
    static string Quote(string s){return "\""+s+"\"";}
    static void Copy(string src,string dest,string h) {
        Need(Path.GetFileName(src)==Name && Path.GetFileName(dest)==Name,"Unexpected file name.");
        using(var locked=File.Open(src,FileMode.Open,FileAccess.Read,FileShare.Read)){
            Match(src,h);
            var pi=new ProcessStartInfo(Path.Combine(Environment.SystemDirectory,"robocopy.exe"),
                Quote(Path.GetDirectoryName(src))+" "+Quote(Path.GetDirectoryName(dest))+" "+Name+" /B /COPY:DAT /IS /IT /IM /R:0 /W:0 /NP /NJH /NJS");
            pi.UseShellExecute=false;
            pi.WorkingDirectory=Environment.SystemDirectory;
            using(var p=Process.Start(pi)){p.WaitForExit();Need(p.ExitCode>=0 && p.ExitCode<8,"Copy failed "+p.ExitCode);}
        }
        Match(dest,h);
    }
    static void Change(string from,string dest,string expected,string wanted,string backups,bool inject) {
        Match(from,wanted);Match(dest,expected);
        if(expected==wanted){Console.WriteLine("Already installed.");return;}
        string dir=Path.Combine(backups,DateTime.UtcNow.ToString("yyyyMMdd-HHmmss-fffffff")+"-"+Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(dir);
        string save=Path.Combine(dir,Name);
        File.Copy(dest,save,false);Match(save,expected);
        File.WriteAllLines(Path.Combine(dir,"info.txt"),new[]{dest,expected,wanted});
        Console.WriteLine("Verified backup: "+dir);
        Match(dest,expected);
        try {Copy(from,dest,wanted); if(inject)throw new Exception("test failure");}
        catch(Exception e) {
            try {if(!File.Exists(dest)||Hash(dest)!=expected)Copy(save,dest,expected);}
            catch(Exception recovery) {throw new Exception("RESTORE FAILED. Backup: "+dir+" "+recovery.Message);}
            throw new Exception("Previous bytes preserved. "+e.Message);
        }
        Console.WriteLine("OK: "+Label(wanted)+" SHA256 "+Hash(dest));
    }
    static string FindBackup(string root,string dest,bool stock){
        if(Directory.Exists(root)){
            string[] dirs=Directory.GetDirectories(root);
            Array.Sort(dirs,StringComparer.Ordinal); Array.Reverse(dirs);
            foreach(var d in dirs){
                string p=Path.Combine(d,Name);
                if(!File.Exists(p))continue;
                string h=Hash(p);
                if(stock && h==Stock)return p;
                string file=Path.Combine(d,"info.txt");
                if(stock || !File.Exists(file))continue;
                var a=File.ReadAllLines(file);
                if(a.Length==3 && String.Equals(a[0],dest,StringComparison.OrdinalIgnoreCase) &&
                   a[1]==h && a[2]==Candidate && h!=Candidate)return p;
            }
        }
        return null;
    }
    static void Inspect(){
        foreach(var proc in Process.GetProcessesByName("L2")){
            using(proc){
                bool seen=false;
                try{
                    foreach(ProcessModule m in proc.Modules){
                        if(!String.Equals(m.ModuleName,Name,StringComparison.OrdinalIgnoreCase))continue;
                        seen=true;
                        Console.WriteLine("PID "+proc.Id+" loaded path: "+m.FileName);
                        Console.WriteLine("DLL on disk: "+Label(Hash(m.FileName)));
                    }
                    if(!seen)Console.WriteLine("PID "+proc.Id+" no x86 UMD seen.");
                }catch(Exception e){Console.WriteLine("Module check unavailable: "+e.Message);}
            }
        }
    }
    static void Run(){
        Need(Environment.Is64BitProcess && Directory.Exists(Desktop),"Need Windows x64 and a Desktop folder.");
        string d=Target(),h=Hash(d);
        Console.WriteLine("BC-250 | NAGI 39v5 | L2 consolidated\n"+d+"\nCurrent: "+Label(h)+"\n"+h);
        Inspect();
        string version=FileVersionInfo.GetVersionInfo(d).ProductVersion ?? "";
        Need(h==Stock || h==R1 || h==Candidate || version.StartsWith("0.7.216.117",StringComparison.Ordinal),"Not a recognized tester.39v5 DLL. Nothing changed.");
        Peers(d);
        Console.WriteLine("1  Install consolidated patch (unsigned test DLL; Windows may reject it)\n2  Undo consolidated patch\n3  Restore signed 39v5 stock from verified backup\nOther key: exit");
        char key=Console.ReadKey(true).KeyChar;
        if(key!='1' && key!='2' && key!='3')return;
        Need(Process.GetProcessesByName("L2").Length==0,"Close L2 first.");
        if((key=='1' && h==Candidate)||(key=='2' && h!=Candidate)||(key=='3' && h==Stock)){
            Console.WriteLine("No change needed.");return;
        }
        string source;string want;
        if(key=='1'){
            if(h!=Stock && h!=R1 && h!=Candidate){
                Console.WriteLine("Existing custom 39v5 DLL is not in the known hash list. A verified backup will be created. Press Y to explicitly authorize replacement.");
                if(Char.ToUpperInvariant(Console.ReadKey(true).KeyChar)!='Y')return;
            }
            source=Path.Combine(AppDomain.CurrentDomain.BaseDirectory,"payload",Name);want=Candidate;
        }else{
            source=FindBackup(Root,d,key=='3');
            if(key=='3' && source==null)source=FindBackup(Path.Combine(Desktop,"BC250-39v5-R2-backups"),d,true);
            if(key=='3' && source==null)source=FindBackup(Path.Combine(Desktop,"BC250-39v5-UMD-backups"),d,true);
            Need(source!=null,"No matching backup. Nothing changed.");
            want=Hash(source);Need(key=='2' ? want!=Candidate : want==Stock,"Invalid backup.");
        }
        Change(source,d,h,want,Root,false);
    }
#if TEST
    static int Main(){
        string tmp=Path.Combine(Path.GetTempPath(),Guid.NewGuid().ToString("N"));
        string a=Path.Combine(tmp,"a",Name),b=Path.Combine(tmp,"b",Name),backup=Path.Combine(tmp,"bak");
        Directory.CreateDirectory(Path.GetDirectoryName(a));Directory.CreateDirectory(Path.GetDirectoryName(b));
        try{
            File.WriteAllText(a,"new");File.WriteAllText(b,"old");
            string ha=Hash(a),hb=Hash(b);
            bool refused=false;
            try{Change(a,b,hb,hb,backup,false);}catch{refused=true;}
            Need(refused && !Directory.Exists(backup),"wrong hash accepted");
            Change(a,b,hb,ha,backup,false);Match(b,ha);
            string f=Directory.GetFiles(backup,Name,SearchOption.AllDirectories)[0];
            Change(f,b,ha,hb,backup,false);Match(b,hb);
            bool failed=false;
            try{Change(a,b,hb,ha,backup,true);}catch(Exception e){failed=e.Message.Contains("test failure");}
            Need(failed,"injection failed");Match(b,hb);
            Console.WriteLine("PASS: rejection, copy, restore and injected failure");return 0;
        }finally{Directory.Delete(tmp,true);}
    }
#else
    static int Main(){
        int rc=0;
        try {Run();}catch(Exception e){Console.WriteLine("ERROR: "+e.Message);rc=1;}
        Console.WriteLine("Enter to exit."); Console.ReadLine();return rc;
    }
#endif
}
