/* SPDX-License-Identifier: GPL-3.0-only */
#define FELUCCA_SYNTH_PARTS 6
#define PITERFLY_READER 1
#include "editor_host.c"

static FILE *log_file;
static char last[ANN_MAX+1];
static int count, dumping, wire;
static void message(const char *kind,const char *s)
{
    if (dumping) printf("%s\t%s\n",kind,s);
    if (log_file) fprintf(log_file,"%s\t%s\n",kind,s);
}
static void drain(void)
{
    rx_n=0;
    rx_take();
    if (!rx_n) return;
    assert(rx_n>=7 && rx_last[0]==240 && rx_last[rx_n-1]==247 && rx_last[4]==ANN_SAY);
    if(wire) fwrite(rx_last,1,rx_n,stdout);
    rx_last[rx_n-1]=0;
    strcpy(last,(char*)rx_last+6);
    count++;
    message(rx_last[5]&ANN_KEEP?"WARN":"MSG",last);
}
static void frame(unsigned elapsed)
{
    fm1_ms+=elapsed;
    ui_draw();
    sr_frame(fm1_ms);
    drain();
}
static void command(int cmd)
{
    uint8_t f[]={0x7d,0x53,0x52,cmd,1};
    usb_sysex(f,cmd==1?5:4);
    if (cmd==1) {
        assert(rx_n==sizeof ANN_NAME+sizeof ANN_WORDS_URL+6);
        assert(!memcmp(rx_last,"\xf0\x7d\x53\x52\x01\x01" ANN_NAME "\0" ANN_WORDS_URL "\xf7",rx_n));
    }
}
static void dump_screen(const char *kind)
{
    ui.force=1;
    ui_draw();
    ann.where=1;
    sr_frame(fm1_ms);
    int d=dumping;
    dumping=0;
    drain();
    dumping=d;
    message(kind,last);
    if(ui.menu==1 || song_library_open) {
        sr_status(0);
        drain();
        assert(strlen(last)<ANN_MAX);
    }
    if (sr_screen()) for(int i=0;i<4;i++) if (*sr_dials[i]) message("KNOB",sr_dials[i]);
}
static void speakdump(void)
{
    dumping=1;
    for (unsigned e=0;e<NENGINES;e++) {
        set_engine_of(TSEL,e);
        for(unsigned j=0;j<ENGINES[e]->npresets;j++) {
            apply_preset_to(TSEL,j);
            go_home();
            dump_screen("SCREEN");
        }
        for(unsigned p=0;p<NPAGES;p++) {
            ui.page=p;
            const page_t *pg=cur_page();
            if (!page_shown(pg)||pg->scope==SC_DRUM) continue;
            dump_screen("SCREEN");
            if (pg->scope==SC_TRACK || pg->scope==SC_ENGINE || pg->scope==SC_GLOBAL)
                for(unsigned i=0;i<4;i++) {
                    int16_t *vp;
                    const param_desc_t *d=page_desc(pg,i,&vp);
                    if(!d || !d->names || !d->label) continue;
                    for(int v=d->min;v<=d->max;v++) {
                        char b[16]; const char *u;
                        param_format(d,v,b,&u);
                        sr_dial(i,d->label,b,u);
                        message("KNOB",sr_dials[i]);
                    }
                }
        }
    }
    for (int p=0;p<NPAGES;p++) if(PAGES[p].graph==GR_INS && PAGES[p].id[0]==P_ITYPE) {
        ui.page=p;
        for(int i=0;i<IT_N;i++) {
            TSEL->p[P_ITYPE]=i;
            for(ui.grain_pair=0;ui.grain_pair<4;ui.grain_pair++) dump_screen("SCREEN");
        }
    }
    ui.page=page_first(FAM_SEQ);
    for(ui.sheet=1;ui.sheet<=6;ui.sheet++) dump_screen("ROW");
    ui.sheet=0;
    for(int p=0;p<NPAGES;p++) if(PAGES[p].scope==SC_SONG) {
        ui.page=p; song_library_open=1;
        for(int j=0;j<8;j++) {song_library_pick(j); dump_screen("ROW");}
        song_library_open=0;dump_screen("SCREEN");
    }
    go_home();
    rec_wait=1;dump_screen("SCREEN");rec_tempo=1;dump_screen("SCREEN");rec_count=1;dump_screen("SCREEN");rec_tempo=rec_count=0;ci_on=1;dump_screen("SCREEN");ci_on=rec_wait=0;
    ft_on=1;dump_screen("SCREEN");ft_on=0;
    for(ui.hold_kind=1;ui.hold_kind<=2;ui.hold_kind++) dump_screen("HELP");
    ui.hold_kind=0;
    for(song.sel=0;song.sel<NTRK;song.sel++) {
        go_home();
        dump_screen("SCREEN");
        for(ui.layer=1;ui.layer<LY_COUNT;ui.layer++) dump_screen("HELP");
        ui.layer=0;
        if(!is_drum(TSEL)) continue;
        ui.page=page_first(FAM_TRK)+1;
        for(drum_page=0;drum_page<3;drum_page++)
            for(drum_lane=0;drum_lane<DRUM_LANES;drum_lane++) dump_screen("SCREEN");
        drum_lane=drum_page=0;
        for(ui.sheet=1;ui.sheet<=6;ui.sheet++) dump_screen("ROW");
        ui.sheet=0;
        for(int j=0;j<DRUM_KITS;j++) {TSEL->p[P_E0]=j;dump_screen("SCREEN");}
    }
    song.sel=0;
    go_home();
    ui.layer=LY_FX;
    for(int i=0;i<PUNCH_NFX;i++) {punch.req=i;dump_screen("HELP");}
    punch.req=-1;
    ui.layer=LY_STEP;
    step_down(2);drain();ui.step_held=4;
    dump_screen("HELP");
    step_up(2);ui.step_held=0;
    ui.layer=0;ui.page=page_first(FAM_SEQ);ui.cursor=2;dump_screen("SCREEN");go_home();
    ui.layer=0;
    ui.menu=1;
    for(ui.menu_sel=0;ui.menu_sel<MI_COUNT;ui.menu_sel++) dump_screen("ROW");
    ui.menu_sel=0;
    ui.menu=2;dump_screen("SCREEN");ui.menu=0;
    for(unsigned i=0;i<ARR_SCENES;i++) {sr_text[0]=0;sr_pattern(i);message("MSG",sr_text);}
}
static void regression(void)
{
    const uint8_t info[]={ED_HDR0,ED_HDR1,ED_HDR2,ED_INFO};
    const uint8_t dump[]={ED_HDR0,ED_HDR1,ED_HDR2,ED_DUMP};
    const uint8_t backup[]={ED_HDR0,ED_HDR1,ED_HDR2,ED_BK_LIST};
    frame(0);
    assert(!ann_on() && !count);
    command(1);
    assert(ann_on());
    frame(0);
    assert(strstr(last,"Home 1-4") && strstr(last,"K4 pan"));
    frame(16);
    assert(strstr(last,"Tempo"));
    command(1);
    int before=count;
    frame(16);
    assert(before==count);
    command(3);frame(0);
    assert(strstr(last,"Home"));
    frame(16);
    before=count;
    for(int i=1;i<=5;i++) {TSEL->p[P_PAN]=i;frame(20);}
    frame(119);
    assert(count==before);
    frame(1);
    assert(count==before+1 && strstr(last,"pan 5"));
    ui.page=page_first(FAM_LFO);frame(1);
    ui.page=page_first(FAM_ENV);frame(60);
    frame(199);
    assert(count==before+1);
    frame(1);
    assert(count==before+2 && strstr(last,"ENV page"));
    song.sel=6;go_home();frame(1);frame(200);
    assert(strstr(last,"Track 7 drums"));
    song.sel=7;frame(1);frame(200);
    assert(strstr(last,"Track 8 drums"));
    song.sel=0;ui.layer=LY_STEP;frame(1);frame(200);
    step_down(11);drain();
    assert(!strcmp(last,"Step 12 on"));
    step_down(11);step_up(11);drain();
    assert(!strcmp(last,"Step 12 off"));
    ui.layer=0;go_home();frame(1);frame(200);
    ui_message("NO SPACE: EXPORT/DELETE");frame(1);
    assert(rx_last[5]==3 && strstr(last,"NO SPACE"));
    before=count;
    ui_message("NO SPACE: EXPORT/DELETE");frame(16);
    assert(count==before);
    ui_message("OCT- AGAIN: DELETE");frame(1);
    assert(rx_last[5]==3 && strstr(last,"DELETE"));
    song.playing=1;frame(1);
    assert(!strcmp(last,"Play"));
    before=count;
    for(int j=0;j<16;j++) {TSEL->seq_idx=j;frame(16);}
    assert(count==before);
    song.playing=0;frame(1);
    usb_sysex(info,sizeof info);
    assert(rx_last[4]==ED_INFO && rx_last[rx_n-1]==247);
    usb_sysex(dump,sizeof dump);
    assert(rx_last[4]==ED_DUMP && rx_n>192 && rx_last[rx_n-1]==247);
    const uint8_t read_song[]={ED_HDR0,ED_HDR1,ED_HDR2,ED_SONG_LIBRARY,4,0};
    usb_sysex(read_song,sizeof read_song);
    assert(reader_busy());
    fm1_ms+=999;
    assert(reader_busy());
    fm1_ms++;
    assert(!reader_busy());
    memset(sx_frame,0,4);
    sx_ready=1; sx_frame_len=4;
    assert(ed_service()==1 && sx_ready);
    ota_frame_done();
    usb_sysex(backup,sizeof backup);
    assert(rx_last[4]==ED_BK_LIST && reader_busy());
    before=so_w;
    ann_say("Busy",0,ANN_NOW);
    assert(so_w==(unsigned)before);
    project_stage_busy=0;
    for(int gate=0;gate<3;gate++) {
        sx_busy=gate==0;usb.ota_req=gate==1;usb.suspended=gate==2;
        ann_say("Suppressed",0,ANN_NOW);
        assert(so_w==(unsigned)before);
    }
    usb.suspended=0;
    char big[ANN_MAX+1];
    memset(big,'a',ANN_MAX);big[ANN_MAX]=0;
    for(int room=0;room<56;room++) {
        so_w=so_r+SXQ-room;
        uint32_t w=so_w;
        ann_say(big,0,ANN_NOW);
        assert(so_w==w);
    }
    so_w=so_r;
    ann_say(big,0,ANN_NOW);
    assert(so_w-so_r==56);
    rx_n=0;rx_take();assert(rx_n==167 && rx_last[166]==247);
    command(2);
    assert(!ann_on());
    command(1);frame(1);
    frame(5001);
    assert(!ann_on() && !ann.later_set);
    command(1);frame(1);
    usb.config=0;frame(1);
    assert(!ann_on());
    usb.config=1;command(1);frame(1);
    assert(ann_on() && strstr(last,"Home"));
    usb.resets++;command(1);frame(1);
    assert(strstr(last,"Home"));
    frame(16);
    for (unsigned j=0;j<NPAGES;j++) if(PAGES[j].scope==SC_SONG) ui.page=j;
    song_library_open=1;
    song_library_pick(0);
    song_library_input(1u<<panel.btn[B_SAVE],0);
    frame(1);
    assert(!song_library_used(0) && !strcmp(last,"EMPTY SONG") && rx_last[5]==3);
    step_down(1);step_up(1);drain();
    strcpy(song_name,"NIGHT");
    song_library_input(1u<<panel.btn[B_SAVE],0);
    frame(1);
    assert(song_library_used(0) && !strcmp(last,"SONG SAVED"));
    command(3);frame(1);
    assert(strstr(last,"NIGHT stored") && strstr(last,"1 of 8"));
    frame(16);assert(strstr(last,"KiB free"));
    song_library_input(1u<<panel.btn[B_OCTDN],0);
    frame(1);assert(song_library_used(0) && rx_last[5]==3 && strstr(last,"AGAIN"));
    song_library_input(1u<<panel.btn[B_OCTDN],0);
    frame(1);assert(!song_library_used(0) && !strcmp(last,"SONG DELETED"));
    song_library_open=0; go_home();
    ui.menu=1;ui.menu_sel=MI_USB;
    command(3);frame(1);assert(strstr(last,"USB AUDIO"));
    frame(16);assert(strstr(last,"USB HOST") && strstr(last,"USB ROUTE"));
    puts("reader protocol, timing, sequence, UI, song storage, editor and queue PASS");
}

int main(int argc,char **argv)
{
    harness_init();go_home();
    if(argc>1 && !strcmp(argv[1],"--test")) {regression();return 0;}
    if(argc>1 && !strcmp(argv[1],"--wire")) {
        wire=1;
        command(1);
        fwrite(rx_last,1,rx_n,stdout);
        frame(0);frame(16);
        ui_message("NO SPACE: EXPORT/DELETE");frame(16);
        return 0;
    }
    if(argc>1 && !strncmp(argv[1],"--audio",7)) {
        if(!strcmp(argv[1],"--audio-listen")) command(1);
        for(unsigned t=0;t<NPART;t++) trk_note_on(&trk[t],48+t,80);
        int audible=0;
        for(int j=0;j<512;j++) {
            if(j%24==0) {trk_note_on(&trk[6],36,100); trk_note_on(&trk[7],38,100);}
            int32_t out[CTL*2];
            mix_block(out,CTL);
            for(int i=0;i<CTL*2;i++) audible |= out[i];
            assert(fwrite(out,sizeof out,1,stdout)==1);
            if(j%16==0) {
                song.sel=(j/16)%NTRK;
                if(ann_on()) command(3);
                frame(16);
            }
        }
        assert(audible && (argc<2 || strcmp(argv[1],"--audio-listen") || count>=32));
        return 0;
    }
    const char *path=getenv("PITERFLY_SAID_LOG");
    if(path) {log_file=fopen(path,"a");assert(log_file);command(1);frame(0);}
    FILE *f=argc>1?fopen(argv[1],"r"):stdin;
    assert(f);
    char line[256];
    while(fgets(line,sizeof line,f)) {
        line[strcspn(line,"\r\n")]=0;
        if(!*line || *line=='#') continue;
        if(!strcmp(line,"listen")) {command(1);frame(0);}
        else if(!strcmp(line,"where")) {command(3);frame(0);}
        else if(!strcmp(line,"speakdump")) speakdump();
        else if(!strncmp(line,"said ",5)) {
            if(!strstr(last,line+5)) {fprintf(stderr,"%s, got %s\n",line,last);return 1;}
        } else if(!strncmp(line,"track ",6)) {song.sel=atoi(line+6)-1;frame(1);frame(201);}
        else if(!strncmp(line,"toast ",6)) {ui_message(line+6);frame(1);}
        else if(!strncmp(line,"wait ",5)) frame(atoi(line+5));
        else return 2;
    }
    return 0;
}
