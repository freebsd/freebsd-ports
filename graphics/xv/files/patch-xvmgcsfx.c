--- src/xvmgcsfx.c.orig	2026-02-27 17:44:50 UTC
+++ src/xvmgcsfx.c
@@ -209,8 +209,7 @@ static int  w_p_fail=0;
 /*--------------------------------------------------------------------------*/
 
 /***************************************************/
-void mgcsfx_handler(sig)
-     int sig;
+void mgcsfx_handler(int sig)
 {
 #ifdef USE_SIGCHLD
   int pid, pst;
@@ -238,7 +237,7 @@ void mgcsfx_handler(sig)
   /* Quit(1); */ /*exit(1);*/
 }
 
-void mgcsfx_handler_setup()
+void mgcsfx_handler_setup(void)
 {
 #ifdef SVR4
   xv_signal(SIGPIPE, (void (*)PARM((int))) mgcsfx_handler);
@@ -256,7 +255,7 @@ void mgcsfx_handler_setup()
 
 /***************************************************/
 #ifdef USE_MGCSFX_PREPROCESSOR
-static char *get_tmp_fname()
+static char *get_tmp_fname(void)
 {
   static char tmp[MAXPATHLEN+1];
 
@@ -276,8 +275,7 @@ static char *get_tmp_fname()
   return tmp;
 }
 
-static char *make_preprocessed_file(fname)
-     char *fname;
+static char *make_preprocessed_file(char *fname)
 {
   char buf[512];
   char *tmp_name;
@@ -308,10 +306,7 @@ static char *make_preprocessed_file(fname)
 
 /***************************************************/
 /* 認識できるファイルかどうか調べる */
-int is_mgcsfx(fname,buffer,size)
-     char          *fname;
-     unsigned char *buffer;
-     int            size;
+int is_mgcsfx(char *fname, unsigned char *buffer, int size)
 {
   mgcsfxtab          *magic;
   FILE               *fp;
@@ -354,8 +349,7 @@ int is_mgcsfx(fname,buffer,size)
 }
 
 #ifdef HAVE_MGCSFX_AUTO
-char *mgcsfx_auto_input_com(fname)
-char *fname;
+char *mgcsfx_auto_input_com(char *fname)
 {
   static char command[1024];
   mgcsfxtab       *magic;
@@ -394,8 +388,7 @@ char *fname;
 #endif /* HAVE_MGCSFX_AUTO */
 
 /***************************************************/
-static mgcsfxtab *free_mgcsfx(m)
-     mgcsfxtab *m;
+static mgcsfxtab *free_mgcsfx(mgcsfxtab *m)
 {
   mgcsfxtab *next;
   if(m == NULL) return NULL;
@@ -418,9 +411,8 @@ static mgcsfxtab *free_mgcsfx(m)
  *  改行なら改行を返す(改行で区切られた場合は '\n' をストリームに戻す)
  */
 #define CBUF_SIZE 1024
-static char *fgettoken(fp, c)
-     FILE *fp;
-     int   c; /* Real mean is char */
+static char *fgettoken(FILE *fp, int c)
+     /* int c; Real mean is char */
 {
   char *buf;
   char *buf2;
@@ -492,8 +484,7 @@ static char *fgettoken(fp, c)
 /***************************************************/
 /* 文字列中の特殊記号(\)を正しいものにする
  */
-static int string_fin(string_data)
-     char *string_data;
+static int string_fin(char *string_data)
 {
   char *cptr;
   char *ptr;
@@ -585,8 +576,7 @@ static int string_fin(string_data)
 }
 
 /***************************************************/
-static int type_mgcsfx(str)
-     char *str;
+static int type_mgcsfx(char *str)
 {
   if(str == NULL){
     return T_UNKNOWN;
@@ -610,8 +600,7 @@ static int type_mgcsfx(str)
 }
 
 /***************************************************/
-static int type_image(str)
-     char *str;
+static int type_image(char *str)
 {
   if(str == NULL){
     return IT_UNKNOWN;
@@ -695,9 +684,7 @@ FILENAME, LINENUM, MAGICNUMBER);
 /*--------------------------------------------------------------------------*/
 
 /***************************************************/
-static void read_mgcsfx(mgcsfx_table, fname)
-     mgcsfxtab **mgcsfx_table;
-     char       *fname;
+static void read_mgcsfx(mgcsfxtab **mgcsfx_table, char *fname)
 {
   FILE *fp;
   char *s;
@@ -1147,10 +1134,8 @@ next3:;
 
 /***************************************************/
 /* マジックナンバー定義ファイル名を得て、読み込ませる */
-static void init_mgcsfx ()
+static void init_mgcsfx (void)
 {
-  extern char *getenv ();
-
   char      *home_dir;
   char       fname[1024];
   mgcsfxtab *entry;
@@ -1219,10 +1204,7 @@ static void init_mgcsfx ()
 /***************************************************/
 /* マジックナンバーを調べて、定義しているテーブルを検索する
    マジックナンバーのテーブルを読み込んでいないなら読み込む */
-static mgcsfxtab *find_mgcsfx (fname, buffer, buffer_size)
-     char           *fname;
-     unsigned char  *buffer;
-     int             buffer_size;
+static mgcsfxtab *find_mgcsfx (char *fname, unsigned char *buffer, int buffer_size)
 {
   mgcsfxtab *entry;
   int16      buf16;
@@ -1302,9 +1284,7 @@ int
 /* マジックナンバーの定義を調べて、それにあわせたコマンドを実行する */
 /* if OK return 1, else if ERROR return 0 */
 int
-LoadMGCSFX(file_name, pinfo)
-     char    *file_name;
-     PICINFO *pinfo;
+LoadMGCSFX(char *file_name, PICINFO *pinfo)
 {
   unsigned char *buffer;
   int            size;
@@ -1394,7 +1374,7 @@ LoadMGCSFX(file_name, pinfo)
 	 close(2);
 	 open("/dev/null", O_WRONLY);
 	 close(fd[0]);
-	 execl("/bin/sh", "/bin/sh", "-c", command, 0);
+	 execl("/bin/sh", "/bin/sh", "-c", command, NULL);
 	_exit(127);
       }
 
@@ -1553,8 +1533,7 @@ int getOutputCom PARM((void));
 
 /***************************************************/
 /* どれを選んだか調べる。０はコマンドを入力するものとする */
-static mgcsfxtab *get_mgcsfx(ms_type)
-     int ms_type;
+static mgcsfxtab *get_mgcsfx(int ms_type)
 {
   mgcsfxtab *magic;
   int        i;
@@ -1571,17 +1550,22 @@ static
 /* 外部コマンドを実行して、それに出力する */
 /* if OK return 0, else if ERROR return -1 */
 static
-int WriteMGCSFX(fp,pic,ptype,w,h,rmap,gmap,bmap,numcols,colorstyle,file_name,
-		ms_type, file, comment)
-     FILE **fp;
-     byte  *pic;
-     int    ptype, w,h;
-     byte  *rmap, *gmap, *bmap;
-     int    numcols, colorstyle;
-     char  *file_name;
-     int    ms_type;
-     int    file; /* file descriptor */
-     char  *comment;
+int WriteMGCSFX(
+     FILE **fp,
+     byte  *pic,
+     int    ptype,
+     int    w,
+     int    h,
+     byte  *rmap,
+     byte  *gmap,
+     byte  *bmap,
+     int    numcols,
+     int    colorstyle,
+     char  *file_name,
+     int    ms_type,
+     int    file, /* file descriptor */
+     char  *comment
+)
 {
   mgcsfxtab *magic;
 
@@ -1624,9 +1608,9 @@ int WriteMGCSFX(fp,pic,ptype,w,h,rmap,gmap,bmap,numcol
       open("/dev/null", O_WRONLY);
       close(fd[1]);
       if(ms_type == 0){
-	execl("/bin/sh", "/bin/sh", "-c", output_command_ex, 0);
+	execl("/bin/sh", "/bin/sh", "-c", output_command_ex, NULL);
       }else{
-	execl("/bin/sh", "/bin/sh", "-c", magic->output_command, 0);
+	execl("/bin/sh", "/bin/sh", "-c", magic->output_command, NULL);
       }
       _exit(127);
     }
@@ -1728,7 +1712,7 @@ int WriteMGCSFX(fp,pic,ptype,w,h,rmap,gmap,bmap,numcol
 }
 
 /***************************************************/
-void CreateMGCSFXW()
+void CreateMGCSFXW(void)
 {
   int	     y;
   int        type_num;
@@ -1800,8 +1784,7 @@ void CreateMGCSFXW()
 
 
 /***************************************************/
-void MGCSFXDialog(vis)
-     int vis;
+void MGCSFXDialog(int vis)
 {
   if (vis) {
     CenterMapWindow(mgcsfxW, msbut[MS_BOK].x + msbut[MS_BOK].w/2,
@@ -1813,8 +1796,7 @@ void MGCSFXDialog(vis)
 
 
 /***************************************************/
-int MGCSFXCheckEvent(xev)
-     XEvent *xev;
+int MGCSFXCheckEvent(XEvent *xev)
 {
   /* check event to see if it's for one of our subwindows.  If it is,
      deal accordingly, and return '1'.  Otherwise, return '0' */
@@ -1872,9 +1854,7 @@ int MGCSFXCheckEvent(xev)
 
 
 /***************************************************/
-int MGCSFXSaveParams(fname, col)
-     char *fname;
-     int col;
+int MGCSFXSaveParams(char *fname, int col)
 {
   colorType = col;
   strcpy(DialogFileName, GetDirFName());
@@ -1883,8 +1863,7 @@ int MGCSFXSaveParams(fname, col)
 
 /***************************************************/
 /* ダイアログを表示するときの処理 */
-static void drawMSD(x,y,w,h)
-     int x,y,w,h;
+static void drawMSD(int x, int y, int w, int h)
 {
   int        i;
   XRectangle xr;
@@ -1910,8 +1889,7 @@ static void drawMSD(x,y,w,h)
 
 /***************************************************/
 /* ダイアログをクリックしたときの処理 */
-static void clickMSD(x,y)
-     int x,y;
+static void clickMSD(int x, int y)
 {
   int   i;
   BUTT *bp;
@@ -1936,8 +1914,7 @@ static void clickMSD(x,y)
 
 /***************************************************/
 /* ボタン(Ok, Cancel) の処理 */
-static void doCmd(cmd)
-     int cmd;
+static void doCmd(int cmd)
 {
   int rv;
 
@@ -1966,7 +1943,7 @@ static void doCmd(cmd)
 }
 
 /*******************************************/
-static int writeMGCSFX()
+static int writeMGCSFX(void)
 {
   int   rv, type;
   int   ptype, w, h, pfree, nc;
@@ -2019,8 +1996,7 @@ static int writeMGCSFX()
 
 
 /***************************************/
-static void changeSuffix(ms_type)
-     int ms_type;
+static void changeSuffix(int ms_type)
 {
   /* see if there's a common suffix at the end of the DialogFileName.
      if there is, remember what case it was (all caps or all lower), lop
@@ -2067,7 +2043,7 @@ static void changeSuffix(ms_type)
 
 /***************************************************/
 /* ダイアログ内にファイルネームを表示するときの処理 (下請け)*/
-static void redrawNamMSD()
+static void redrawNamMSD(void)
 {
   int cpos;
 
@@ -2101,7 +2077,7 @@ static void redrawNamMSD()
 
 /***************************************************/
 /* ダイアログ内にファイルネームを表示する */
-static void showFNamMSD()
+static void showFNamMSD(void)
 {
   int len;
 
@@ -2137,8 +2113,7 @@ static void showFNamMSD()
 
 /***************************************************/
 /* キー入力したときの処理 */
-static int keyinMSD(c)
-     int c;
+static int keyinMSD(int c)
 {
   /* got keypress in dirW.  stick on end of DialogFileName */
   int len;
@@ -2221,7 +2196,7 @@ static int keyinMSD(c)
 
 
 /*******************************************/
-int getInputCom()
+int getInputCom(void)
 {
   static const char *labels[] = { "\nOk", "\033Cancel" };
   int                i;
@@ -2238,7 +2213,7 @@ int getInputCom()
   }
 }
 
-int getOutputCom()
+int getOutputCom(void)
 {
   static const char *labels[] = { "\nOk", "\033Cancel" };
   int                i;
