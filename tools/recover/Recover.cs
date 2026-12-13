// Recovery only. No installation of R2 or changes to Windows settings.
using System;
using System.IO;
using System.Diagnostics;
using System.Collections.Generic;
using System.Security.Cryptography;
using System.Text;
using Microsoft.Win32;

using System.Windows.Forms;
using System.Drawing;

static class Recovery {
    static string lastBackup="";
    const string Name="amdgpu_wddm_d3d1232.dll";
#if TEST
    static string R2, R1, Stock;
#else
    const string R2="ec256600b0654c20d62a306a7274502c547b58b43d6c328966b5d782c4b98e4a";
    const string R1="1a5442a5531c473454e7ad1c5f00c255d06b294c1bc29e20ee573e43ee93377a";
    const string Stock="ad1e71c9ebd67e9e66551cb23af69ea3a9cabde906f77da65e199f775aa14efa";
#endif
    static readonly string Desktop=Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory);
    static readonly string Root=Path.Combine(Desktop,"BC250-39v5-R2-backups");
    static string Hash(string f) {
        using(var s=File.OpenRead(f)) using(var a=SHA256.Create())
            return BitConverter.ToString(a.ComputeHash(s)).Replace("-","").ToLowerInvariant();
    }
    static void Need(bool b,string msg) {if(!b) throw new Exception(msg);}
    static string Label(string h) {return h==Stock?"39v5 stock":h==R1?"39v5 R1":h==R2?"39v5 R2":"unknown";}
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
    static string Quote(string s){return "\""+s+"\"";}
    static void Copy(string src,string dest,string h) {
        Need(Path.GetFileName(src)==Name && Path.GetFileName(dest)==Name,"Unexpected file name.");
        using(var locked=File.Open(src,FileMode.Open,FileAccess.Read,FileShare.Read)){
            Match(src,h);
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
                if(stock || !File.Exists(file))continue;
                var a=File.ReadAllLines(file);
                if(a.Length==3 && String.Equals(a[0],dest,StringComparison.OrdinalIgnoreCase) &&
                   a[1]==h && a[2]==R2 && (h==Stock || h==R1))return p;
            }
        }
        return null;
    }
    static bool Allowed(string current,string wanted,bool stock) {
        if(stock)return (current==R2 || current==R1) && wanted==Stock;
        return current==R2 && (wanted==Stock || wanted==R1);
    }
#if TEST
    static int Main(){
        string tmp=Path.Combine(Path.GetTempPath(),Guid.NewGuid().ToString("N"));
        try{
            string dir=Path.Combine(tmp,"backups"),dest=Path.Combine(tmp,"target",Name);
            Directory.CreateDirectory(Path.GetDirectoryName(dest));
            File.WriteAllText(dest,"R2");R2=Hash(dest);
            string r1=Path.Combine(dir,"20261213",Name);
            Directory.CreateDirectory(Path.GetDirectoryName(r1));
            File.WriteAllText(r1,"R1");R1=Hash(r1);
            string orig=Path.Combine(dir,"20261212",Name);
            Directory.CreateDirectory(Path.GetDirectoryName(orig));
            File.WriteAllText(orig,"signed original");Stock=Hash(orig);
            Need(FindBackup(dir,dest,false)==null,"missing info accepted");
            var info=Path.Combine(Path.GetDirectoryName(r1),"info.txt");
            File.WriteAllLines(info,new[]{dest+".wrong",R1,R2});
            Need(FindBackup(dir,dest,false)==null,"wrong path accepted");
            File.WriteAllLines(info,new[]{dest,R1,R2});
            Need(FindBackup(dir,dest,false)==r1 && FindBackup(dir,dest,true)==orig,"selection");
            foreach(string cur in new[]{R2,R1,Stock,"other"}){
                Need(!Allowed(cur,R2,false) && !Allowed(cur,R2,true) && !Allowed(cur,"other",false),"unexpected target");
                Need(Allowed(cur,R1,false)==(cur==R2) && !Allowed(cur,R1,true),"R1 eligibility");
                Need(Allowed(cur,Stock,true)==(cur==R2||cur==R1),"stock eligibility");
            }
            bool failed=false;
            try{Change(r1,dest,R2,R1,dir,true);}catch(Exception ex){failed=ex.Message.Contains("test failure");}
            Need(failed,"injection");Match(dest,R2);
            Change(r1,dest,R2,R1,dir,false);Match(dest,R1);
            Change(orig,dest,R1,Stock,dir,false);Match(dest,Stock);
            File.AppendAllText(r1,"damaged");
            Need(FindBackup(dir,dest,false)==null,"damaged backup accepted");
            Console.WriteLine("PASS: selection, refusal, recovery, R2 to R1 and R1 to original");
            return 0;
        }finally{Directory.Delete(tmp,true);}
    }
#else
    const string Title="BC-250   |   NAGI 39v5   |   Відновлення";
    static void Restore(bool stock,string d,string old){
        Need(Process.GetProcessesByName("L2").Length==0,"Спочатку закрийте всі вікна L2.");
        string source=FindBackup(Root,d,stock);
        if(stock && source==null)source=FindBackup(Path.Combine(Desktop,"BC250-39v5-UMD-backups"),d,true);
        Need(source!=null,"Відповідної резервної копії на робочому столі немає. DLL не змінено.");
        string want=Hash(source);
        Need(Allowed(old,want,stock),"Перехід між цими версіями заборонено.");
        string question="Зараз встановлено "+Label(old)+".\nПовернути "+Label(want)+" з перевіреної копії?\n\n"+
            "Буде замінено одну DLL драйвера для всіх 32-бітних програм D3D12.\n"+
            (want==R1?"R1 є непідписаною тестовою DLL. Windows може її відхилити.\n":"")+
            "Реєстр і файли гри залишаться без змін.\n\n"+source;
        if(MessageBox.Show(question,Title,MessageBoxButtons.YesNo,MessageBoxIcon.Warning,MessageBoxDefaultButton.Button2)!=DialogResult.Yes)return;
        Need(Process.GetProcessesByName("L2").Length==0 && Target()==d,"Закрийте L2 і повторіть перевірку.");
        Change(source,d,old,want,Root,false);
        Match(d,want);
        MessageBox.Show("Відновлено "+Label(want)+". SHA256 перевірено.\n\n"+want+"\n\nКопія попередньої DLL\n"+lastBackup,Title);
    }
    [STAThread]
    static void Main(){
        Application.EnableVisualStyles();
        using(var form=new Form()){
            form.Text=Title;form.StartPosition=FormStartPosition.CenterScreen;
            form.Font=new Font("Segoe UI",10);form.ClientSize=new Size(672,328);
            form.FormBorderStyle=FormBorderStyle.FixedDialog;form.MaximizeBox=false;
            var box=new TextBox{Left=18,Top=16,Width=636,Height=228,Multiline=true,ReadOnly=true,ScrollBars=ScrollBars.Vertical,BackColor=Color.White};
            var undo=new Button{Left=18,Width=248,Top=262,Height=45,Text="Повернути попередню DLL"};
            var stock=new Button{Left=274,Width=246,Top=262,Height=45,Text="Відновити штатну 39v5"};
            var close=new Button{Left=528,Width=126,Top=262,Height=45,Text="Закрити"};
            form.Controls.AddRange(new Control[]{box,undo,stock,close});form.CancelButton=close;
            close.Click+=delegate{form.Close();};
            string d="",h="";
            Action refresh=delegate{
                undo.Enabled=false;stock.Enabled=false;
                try{
                    Need(Environment.Is64BitProcess && Directory.Exists(Desktop),"Потрібні Windows x64 і доступний робочий стіл.");
                    d=Target();h=Hash(d);
                    undo.Enabled=h==R2;stock.Enabled=h==R2 || h==R1;
                    string msg=h==R2?"Закрийте L2 і виберіть «Повернути попередню DLL».":h==R1?
                       "R2 не встановлена. Якщо гра запускається, нічого не змінюйте.":h==Stock?
                       "Вже встановлено оригінальну DLL.":"Невідома версія. Заміна заблокована.";
                    box.Text="На диску зараз     "+Label(h)+"\r\n\r\n"+msg+"\r\n\r\n"+d+"\r\n\r\nSHA256\r\n"+h;
                }catch(Exception e){box.Text="Перевірку зупинено.\r\n"+e.Message;}
            };
            Action<bool> act=delegate(bool original){
                lastBackup="";
                try{Restore(original,d,h);}
                catch(Exception e){MessageBox.Show(e.Message+(lastBackup==""?"":"\n\nКопія\n"+lastBackup),Title,MessageBoxButtons.OK,MessageBoxIcon.Error);}
                refresh();
            };
            undo.Click+=delegate{act(false);};stock.Click+=delegate{act(true);};
            refresh();Application.Run(form);
        }
    }
#endif
}
