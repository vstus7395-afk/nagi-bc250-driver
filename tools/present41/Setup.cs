// x64 Windows UI for the one pinned x86 module. No change on launch.
using System;
using System.IO;
using System.Diagnostics;
using System.Collections.Generic;
using System.Security.Cryptography;
using System.Text;
using Microsoft.Win32;

using System.Windows.Forms;
using System.Drawing;

static class Setup41 {
    static string lastBackup="";
    const string Name="amdgpu_wddm_d3d1232.dll";
#if TEST
    static string R2, R1, Stock, B40, B41;
#else
    const string B40="45aaa015d1993748914f5abd8284ef09e3b5180adce523f80f520909467cdcc2";
    const string B41="__SHA41__";
    const string R2="ec256600b0654c20d62a306a7274502c547b58b43d6c328966b5d782c4b98e4a";
    const string R1="1a5442a5531c473454e7ad1c5f00c255d06b294c1bc29e20ee573e43ee93377a";
    const string Stock="ad1e71c9ebd67e9e66551cb23af69ea3a9cabde906f77da65e199f775aa14efa";
#endif
    static readonly string Desktop=Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory);
    static readonly string Root=Path.Combine(Desktop,"BC250-39v5-B41-backups");
    static string Hash(string f) {
        using(var s=File.OpenRead(f)) using(var a=SHA256.Create())
            return BitConverter.ToString(a.ComputeHash(s)).Replace("-","").ToLowerInvariant();
    }
    static void Need(bool b,string msg) {if(!b) throw new Exception(msg);}
    static string Label(string h) {return h==B40?"№40":h==B41?"№41 Present":h==Stock?"39v5 stock":h==R1?"39v5 R1":h==R2?"39v5 R2":"unknown";}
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
            Need((File.GetAttributes(src)&FileAttributes.ReparsePoint)==0,"Unexpected source link.");
            Need((File.GetAttributes(Path.GetDirectoryName(src))&FileAttributes.ReparsePoint)==0,"Unexpected source folder link.");
            var pi=new ProcessStartInfo(Path.Combine(Environment.SystemDirectory,"robocopy.exe"),
                Quote(Path.GetDirectoryName(src))+" "+Quote(Path.GetDirectoryName(dest))+" "+Name+" /B /COPY:DAT /IS /IT /IM /R:0 /W:0 /NP /NJH /NJS");
            pi.UseShellExecute=false;pi.CreateNoWindow=true;
            pi.WorkingDirectory=Environment.SystemDirectory;
            using(var p=Process.Start(pi)){p.WaitForExit();Need(p.ExitCode>=0 && p.ExitCode<8,"Copy failed "+p.ExitCode);}
        }
        Match(dest,h);
    }
    static void Change(string from,string dest,string expected,string wanted,string backups,bool inject) {
        Match(from,wanted);Match(dest,expected);
        if(expected==wanted){Console.WriteLine("Already installed.");return;}
        Need(!Directory.Exists(backups) || (File.GetAttributes(backups)&FileAttributes.ReparsePoint)==0,"Unsafe backup path.");
        string dir=Path.Combine(backups,DateTime.UtcNow.ToString("yyyyMMdd-HHmmss-fffffff")+"-"+Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(dir);
        string save=Path.Combine(dir,Name);
        File.Copy(dest,save,false);Match(save,expected);
        File.WriteAllLines(Path.Combine(dir,"info.txt"),new[]{dest,expected,wanted});
        lastBackup=dir;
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
        if(Directory.Exists(root) && (File.GetAttributes(root)&FileAttributes.ReparsePoint)==0){
            string[] dirs=Directory.GetDirectories(root);
            Array.Sort(dirs,StringComparer.Ordinal); Array.Reverse(dirs);
            foreach(var d in dirs){
                string p=Path.Combine(d,Name);
                if(!File.Exists(p) || (File.GetAttributes(d)&FileAttributes.ReparsePoint)!=0 || (File.GetAttributes(p)&FileAttributes.ReparsePoint)!=0)continue;
                string h=Hash(p);
                if(stock && h==Stock)return p;
                string file=Path.Combine(d,"info.txt");
                if(stock || !File.Exists(file) || (File.GetAttributes(file)&FileAttributes.ReparsePoint)!=0 || new FileInfo(file).Length>4096)continue;
                var a=File.ReadAllLines(file);
                if(a.Length==3 && String.Equals(a[0],dest,StringComparison.OrdinalIgnoreCase) &&
                   a[1]==h && a[2]==B41 && (h==Stock || h==B40))return p;
            }
        }
        return null;
    }
    enum Operation {Install,Undo,Stock}
    static bool Allowed(Operation op,string current,string wanted){
        if(op==Operation.Install)return (current==Stock || current==B40) && wanted==B41;
        if(op==Operation.Undo)return current==B41 && (wanted==Stock || wanted==B40);
        return op==Operation.Stock && (current==R1 || current==R2 || current==B40 || current==B41) && wanted==Stock;
    }
#if TEST
    static int Main(){
        string tmp=Path.Combine(Path.GetTempPath(),Guid.NewGuid().ToString("N"));
        try{
            Directory.CreateDirectory(tmp);
            string dir=Path.Combine(tmp,"backup"),dest=Path.Combine(tmp,"target",Name);
            Directory.CreateDirectory(Path.GetDirectoryName(dest));
            string src=Path.Combine(tmp,"pkg",Name);
            Directory.CreateDirectory(Path.GetDirectoryName(src));
            File.WriteAllText(src,"B41"); B41=Hash(src);
            File.WriteAllText(dest,"B40"); B40=Hash(dest);
            R1="r1";R2="r2";
            string orig=Path.Combine(dir,"old",Name);
            Directory.CreateDirectory(Path.GetDirectoryName(orig));
            File.WriteAllText(orig,"original");Stock=Hash(orig);
            string[] ids={B41,B40,R2,R1,Stock,"other"};
            int valid=0;
            foreach(string cur in ids)foreach(string want in ids)foreach(Operation op in Enum.GetValues(typeof(Operation))){
                if(!Allowed(op,cur,want))continue;
                Need(cur!=want && cur!="other" && want!="other","unsafe selection");
                Need(want==Stock || want==B41 || (want==B40 && cur==B41),"unsafe target");
                ++valid;
            }
            Need(valid==8 && Allowed(Operation.Install,B40,B41) && !Allowed(Operation.Install,R2,B41),"install matrix");
            Need(FindBackup(dir,dest,true)==orig && FindBackup(dir,dest,false)==null,"backup selection");
            bool fail=false;
            try{Change(src,dest,B40,Stock,dir,false);}catch{fail=true;}
            Need(fail,"wrong hash accepted");Match(dest,B40);
            Change(src,dest,B40,B41,dir,false);Match(dest,B41);
            string prev=FindBackup(dir,dest,false);
            Need(prev!=null && FindBackup(dir,dest+"X",false)==null,"wrong destination");
            Change(prev,dest,B41,B40,dir,false);Match(dest,B40);
            File.WriteAllText(prev,"tampered");
            Need(FindBackup(dir,dest,false)==null,"tampered backup selected");
            fail=false;
            try{Change(src,dest,B40,B41,dir,true);}catch(Exception ex){fail=ex.Message.Contains("test failure");}
            Need(fail,"failure injection");Match(dest,B40);
            Change(orig,dest,B40,Stock,dir,false);Match(dest,Stock);
            Change(src,dest,Stock,B41,dir,false);
            Match(dest,B41);
            string fromStock=FindBackup(dir,dest,false);Need(fromStock!=null,"return to stock");
            Change(fromStock,dest,B41,Stock,dir,false);Match(dest,Stock);
            Console.WriteLine("PASS: 108 eligibility checks, exact backup, tamper, hash mismatch, failure recovery, B40 and stock cycles");
            return 0;
        }finally{Directory.Delete(tmp,true);}
    }
#else
    const string Title="BC-250   |   NAGI 39v5   |   L2 Present №41";
    static string Source(Operation op,string dest){
        if(op==Operation.Install)return Path.Combine(AppDomain.CurrentDomain.BaseDirectory,"payload",Name);
        string src=FindBackup(Root,dest,op==Operation.Stock);
        if(src==null)src=FindBackup(Path.Combine(Desktop,"BC250-39v5-consolidated-backups"),dest,op==Operation.Stock);
        if(src==null && op==Operation.Stock)
            foreach(string f in new[]{"BC250-39v5-R2-backups","BC250-39v5-UMD-backups"}){
                src=FindBackup(Path.Combine(Desktop,f),dest,true);
                if(src!=null)break;
            }
        Need(src!=null,"Не знайдено перевіреної резервної копії. Файл не змінено.");
        return src;
    }
    static void CheckClosed(){
        var ps=Process.GetProcessesByName("L2");
        foreach(var p in ps)p.Dispose();
        Need(ps.Length==0,"Спочатку закрийте всі вікна L2.");
    }
    static void Request(Operation op,string dest,string expected){
        lastBackup="";
        CheckClosed();
        Need(Target()==dest,"Змінився шлях до драйвера. Оновіть перевірку.");
        Match(dest,expected);
        if(op==Operation.Install)Peers(dest);
        string source=Source(op,dest), wanted=Hash(source);
        Need(Allowed(op,expected,wanted),"Невідома DLL або неправильна комбінація версій. Заміну заблоковано.");
        string question="Змінити "+Label(expected)+" на "+Label(wanted)+"?\n\n"+
            "Буде замінено одну системну DLL для всіх 32-бітних програм D3D12. Буде зроблено перевірену резервну копію.\n\n"+
            (wanted!=Stock?"Це непідписана тестова DLL. Windows може її відхилити. Можливі збої графіки та втрата пристрою.\n\n":"")+
            "Закрийте всі програми x86 D3D12. Реєстр і гра залишаться без змін.\n\nSHA256 нового файла\n"+wanted;
        if(MessageBox.Show(question,Title,MessageBoxButtons.YesNo,MessageBoxIcon.Warning,MessageBoxDefaultButton.Button2)!=DialogResult.Yes)return;
        CheckClosed();Need(Target()==dest,"Змінився шлях до драйвера.");
        if(op==Operation.Install)Peers(dest);
        Change(source,dest,expected,wanted,Root,false);
        Match(dest,wanted);
        MessageBox.Show("Файл на диску перевірено. Тепер "+Label(wanted)+"\n\nSHA256\n"+wanted+
            "\n\nКопія попередньої DLL\n"+lastBackup+"\n\nВерсію в уже відкритих процесах не перевірено.",Title);
    }
    [STAThread]
    static void Main(){
        Application.EnableVisualStyles();
        using(var f=new Form()){
            f.Text=Title;f.StartPosition=FormStartPosition.CenterScreen;f.Font=new Font("Segoe UI",10);
            f.AutoScaleMode=AutoScaleMode.Font; f.ClientSize=new Size(720,368);
            f.FormBorderStyle=FormBorderStyle.FixedDialog;f.MaximizeBox=false;
            var status=new Label{Left=18,Top=14,Width=680,Height=35,Font=new Font("Segoe UI",13,FontStyle.Bold)};
            var box=new TextBox{Left=18,Top=54,Width=684,Height=188,Multiline=true,ReadOnly=true,ScrollBars=ScrollBars.Vertical,BackColor=Color.White};
            var install=new Button{Left=18,Width=202,Top=256,Height=46,Text="Встановити №41"};
            var undo=new Button{Left=228,Width=236,Top=256,Height=46,Text="Повернути попередню DLL"};
            var stock=new Button{Left=472,Width=230,Top=256,Height=46,Text="Відновити штатну 39v5"};
            var read=new Button{Left=18,Width=190,Top=314,Height=38,Text="Перевірити ще раз"};
            var close=new Button{Left=552,Width=150,Top=314,Height=38,Text="Закрити"};
            f.Controls.AddRange(new Control[]{status,box,install,undo,stock,read,close});f.CancelButton=close;
            string d="",h="";
            Action refresh=delegate{
                install.Enabled=undo.Enabled=stock.Enabled=false;
                try{
                    Need(Environment.Is64BitProcess && Directory.Exists(Desktop),"Потрібні Windows x64 і доступ до робочого столу.");
                    d=Target();h=Hash(d);
                    status.Text="Зараз на диску    "+Label(h);
                    box.Text=d+"\r\n\r\nSHA256\r\n"+h+"\r\n\r\n"+
                        (Label(h)=="unknown"?"Невідома DLL. Усі зміни заблоковані.":h==B41?"№41 вже встановлено. Результат у грі перевіряється окремо.":
                        "№41 — непідписаний тестовий модуль. Заміна системна для x86 D3D12.")+
                        "\r\nДля відновлення потрібна відповідна резервна копія.";
                    install.Enabled=Allowed(Operation.Install,h,B41);
                    undo.Enabled=Allowed(Operation.Undo,h,B40);
                    stock.Enabled=Allowed(Operation.Stock,h,Stock);
                }catch(Exception ex){status.Text="Не вдалося перевірити DLL";box.Text=ex.Message;}
            };
            Action<Operation> run=delegate(Operation op){
                try{Request(op,d,h);}
                catch(Exception ex){MessageBox.Show(ex.Message+(lastBackup.Length>0?"\n\nРезервна копія\n"+lastBackup:""),Title,MessageBoxButtons.OK,MessageBoxIcon.Error);}
                refresh();
            };
            close.Click+=delegate{f.Close();};read.Click+=delegate{refresh();};
            install.Click+=delegate{run(Operation.Install);};undo.Click+=delegate{run(Operation.Undo);};stock.Click+=delegate{run(Operation.Stock);};
            f.Shown+=delegate{refresh();read.Focus();};
            Application.Run(f);
        }
    }
#endif
}
