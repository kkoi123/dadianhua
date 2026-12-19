/* Fixed-size rows: 16 hex digits, space, 0/1 and LF. No phone numbers or PDUs. */
static void sms_flags_response(void) {
    const char *id = field("id"), *op = field("value");
    if (!valid_hex(id, 16) || strlen(op) != 1 || !strchr("01rd", *op)) {
        error_response(400, "短信标记无效"); return;
    }
    char file[768], mutex[768];
    if (!path(file,sizeof file,root,"private/sms-flags") ||
        !path(mutex,sizeof mutex,runtime,"sms-flags.lock")) {
        error_response(500,"短信记录路径无效"); return;
    }
    int lock = safe_file(mutex,O_RDWR|O_CREAT);
    if (lock < 0 || flock(lock, LOCK_EX)) {
        if (lock >= 0) close(lock);
        error_response(503,"短信状态暂不可用"); return;
    }
    enum { ROW = 19, LIMIT = ROW * 2048 };
    char *data = calloc(LIMIT+1,1);
    size_t used = 0;
    int ok = data != NULL;
    int fd = safe_file(file,O_RDONLY);
    if (fd < 0 && errno != ENOENT) ok = 0;
    if (fd >= 0) {
        FILE *in = fdopen(fd,"r");
        if (!in) { close(fd); ok = 0; }
        else {
            char line[ROW+2];
            while (ok && fgets(line,sizeof line,in)) {
                if (strlen(line)!=ROW || line[16]!=' ' || !strchr("01",line[17]) || line[18]!='\n') { ok=0; break; }
                line[16]=0;
                if (!valid_hex(line,16) || used>=LIMIT) { ok=0; break; }
                if (*op!='r' && !strcmp(line,id)) continue;
                line[16]=' ';
                memcpy(data+used,line,ROW); used+=ROW;
            }
            if (ferror(in)) ok=0;
            fclose(in);
        }
    }
    if (ok && *op!='r') {
        if (*op!='d') {
            if (used==LIMIT) { used-=ROW; memmove(data,data+ROW,used); }
            snprintf(data+used,ROW+1,"%s %s\n",id,op); used+=ROW;
        }
        ok=atomic_write(file,data);
    }
    close(lock);
    if (ok) {
        headers(200,NULL);
        printf("{\"ok\":true,\"flags\":{");
        for (size_t i=0;i<used;i+=ROW)
            printf("%s\"%.16s\":%c",i?",":"",data+i,data[i+17]);
        puts("}}");
    } else error_response(500,"短信状态同步失败");
    free(data);
}
