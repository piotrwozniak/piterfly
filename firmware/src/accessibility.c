/* SPDX-License-Identifier: GPL-3.0-only */
/* Collect the actual dial strings before LCD clipping. No pointers into draw
 * functions survive a call. Only sr_frame compares screens, once per frame. */
#define sr_text main_scratch.speech
_Static_assert(sizeof sr_text == ANN_MAX+1, "reader scratch");
static char sr_dials[4][28];
static struct {
    char message[64];
    uint32_t previous[4], context, toast;
    uint8_t mute, solo, playing, rec, pattern, pending, more, toggled;
    int16_t bpm, octave;
} sr __attribute__((section(".pool")));

static int reader_busy(void)
{
    /* Song export consists of individually addressed reads with no END.
     * Hold off across the burst. Backup/restore owns the project stage. */
    return project_stage_locked(fm1_ms) || (uint32_t)(reader_export_until-fm1_ms-1u)<1000u;
}

static void sr_add(const char *s)
{
    unsigned n = str_len(sr_text);
    if (!s || !*s || n >= ANN_MAX-1) return;
    if (n) sr_text[n++] = ' ';
    str_cpy(sr_text+n, s, sizeof sr_text-n);
}
static void sr_num(int n)
{
    char b[12];
    fmt_int(b,n);
    sr_add(b);
}
static void sr_pos(int n, int total)
{
    sr_num(n);
    sr_add("of");
    sr_num(total);
}

/* Sink boundary. Delays apply to replacement readouts, never warnings. */
static void sr_emit(const char *text, uint32_t flags, uint32_t delay)
{
    if (delay) ann_later(text, flags, delay, fm1_ms);
    else ann_say(text, 0, flags);
}

static void sr_dial(uint32_t k, const char *label, const char *value, const char *unit)
{
    sr_text[0] = 0;
    if (ui.layer==LY_MIX) sr_add("Track");
    if (ui.layer==LY_STEP && ui.step_held && k==2) value="";
    if (ui.layer==LY_STEP && ui.step_held && k==1 && is_drum(TSEL)) {
        uint32_t w=0;
        while (!(ui.step_held>>w&1)) w++;
        value=LV_NAME[dstep_lvl(&TSEL->dstep[(ui.step_page*16+w)%NSTEP],pen_lane)];
    }
    if (on_drum_page() && !ui.layer && !k && drum_page!=1) value=LANE_NAME[drum_lane];
    if (str_eq(label,"swing") || (!ui.layer && str_eq(label,"level") && !on_drum_page())) unit="%";
    if (*label) {
        sr_add(label);
        if (str_eq(value,"--")) {
            if (ui.layer || (cur_page()->graph!=GR_USER && cur_page()->graph!=GR_SLOTS &&
                cur_page()->id[0]!=G_CLRSEQ)) sr_add("off");
        } else sr_add(value);
        sr_add(unit);
    }
    str_cpy(sr_dials[k],sr_text,sizeof sr_dials[k]);
}

/* The LCD toast only has 23 characters. Preserve the full prompt. */
static void sr_message(const char *a, const char *b)
{
    str_cpy(sr.message,a,sizeof sr.message);
    unsigned n = str_len(sr.message);
    str_cpy(sr.message+n,b,sizeof sr.message-n);
    sr.pending = 1;
}

static void sr_step(uint32_t index, int on)
{
    sr_text[0] = 0;
    sr.toggled=1;
    sr_add("Step");
    sr_num(index+1);
    sr_add(on ? "on" : "off");
    sr_emit(sr_text,ANN_NOW,0);
}

static void sr_pattern(uint32_t index)
{
    sr_add("Pattern");
    sr_add(N_SECT[index % ARR_SCENES]);
}

static void sr_track(void)
{
    const track_t *t = TSEL;
    char b[16];
    sr_add("Track");
    sr_num(song.sel+1);
    if (is_drum(t)) {
        uint32_t kit = drum_kit_for(t);
        sr_add("drums kit");
        sr_num(kit+1);
        sr_add(DRUM_KIT_NAMES[kit]);
        if (kit>=DRUM_SYN) {
            memcpy(b,dsu_kit(kit-DRUM_SYN)->name,8);
            b[8]=0;
            sr_add(b);
        }
    } else {
        sr_add("synth");
        sr_add(ENGINES[t->eng_req % NENGINES]->name);
        trk_short_name(song.sel,b);
        sr_add(",");
        sr_add(b);
    }
    if (t->p[P_MUTE]) sr_add("muted");
    if (song.solo >> song.sel & 1) sr_add("solo");
}

/* Screen identity also includes the current selection on lists. */
static int sr_screen(void)
{
    const page_t *pg = cur_page();
    uint32_t n,k;
    sr_text[0] = 0;
    if (ui.menu) {
        uint16_t color;
        k = ui.menu_sel % MI_COUNT;
        if (ui.menu == 2) sr_add("About " ANN_NAME);
        else {
            sr_add("Menu");
            sr_add(MS_NAME[mi_sec(k)]);
            sr_add("knob");
            sr_num(mi_row(k)+1);
            sr_add(MI_NAME[k]);
            sr_add(mi_value(k,&color));
            sr_pos(k+1,MI_COUNT);
        }
        return 0;
    }
    if (ui.hold_kind) {
        if (ui.hold_kind == 1) {
            sr_add("Record button hold to clear track");
            sr_num(ui.hold_trk+1);
        } else sr_add("Save button hold to store project");
        sr_add("Release to cancel");
        return 0;
    }
    if (ui.layer) {
        sr_add(B_NAME[LAYER_BTN[ui.layer]]);
        sr_add("button");
        sr_add(LAYER_NAME[ui.layer]);
        if (ly_lock) sr_add("locked");
        int fx=punch.req;
        if (ui.layer==LY_FX && (unsigned)fx<PUNCH_NFX) sr_add(PSHORT[fx]);
        else sr_add(layer_sub_shown);
        sr_add(hdr_r);
        if (ui.step_held && ui.layer == LY_STEP) {
            for (k=0; !(ui.step_held >> k & 1); k++) {}
            k = (ui.step_page*16+k)%NSTEP;
            sr_add("Step");
            sr_num(k+1);
            sr_num(1+(is_drum(TSEL) ? dstep_rat(&TSEL->dstep[k],pen_lane) : TSEL->step[k].rat & 3));
            sr_add("hits");
            sr_add("KSTEP");
        }
        return 1;
    }
    if ((rec_wait || ft_on) && !on_song_page()) {
        sr_add(ft_on ? "Free take" : ci_on ? "Count in" : "Record armed");
        sr_track();
        return !ft_on;
    }
    if (on_song_page()) {
        if (song_library_open) {
            sr_add("Songs");
            sr_add(song_name);
            sr_add(song_library_used(song_library_slot) ? "stored" : "empty");
            sr_add("KLIB");
            sr_add("letter");
            sr_num(song_name_pos+1);
            char ch[2]={song_name[song_name_pos],0};
            sr_add(ch[0]>' '?ch:"space");
            sr_pos(song_library_slot+1,8);
        } else {
            sr_add(arrangement_enabled ? "Song" : "Loop");
            sr_add("entry");
            sr_pos(song_cursor+1,arrangement.count);
            sr_pattern(arrangement.entry[song_cursor].scene);
            sr_num(arrangement.entry[song_cursor].bars);
            sr_add("bars");
            sr_add("KSONG");
        }
        return 0;
    }
    if (vis_shown()) { sr_add("Visualizer"); return 0; }
    if (ui.sheet) {
        int d = on_drum_page();
        k = d ? drum_cursor : ui.cursor;
        const track_t *t = d ? TDRUM_UI : TSEL;
        sr_add("Step");
        sr_num(k+1);
        sr_add((d ? DSHEET_N : SHEET_N)[ui.sheet-1]);
        if (ui.sheet == 1) {
            if (d) sr_num(1+dstep_rat(&t->dstep[k],drum_lane));
            else sr_add(t->step[k].flags & SF_SLIDE ? "on" : "off");
        } else if (ui.sheet == 2) sr_num(t->micro[k]);
        else if (ui.sheet == 3) sr_add(FILL_N[step_fill(t,k)%3]);
        sr_add("KEDIT");
        sr_pos(ui.sheet,6);
        return 0;
    }
    if (ui.home || pg->scope == SC_TRK)
        sr_add(song.sel < 4 ? "Home 1-4" : "Home 5-8");
    else if (on_drum_page()) {
        sr_add(!drum_page ? "Grid" : drum_page==1 ? "Kit" : "Sound");
        sr_pos(drum_page+1,3);
    } else {
        const char *title = pg->scope == SC_ENGINE ?
            ENGINES[TSEL->eng_req % NENGINES]->page_title[pg->id[0]!=P_E0] : 0;
        sr_add(title ? title : pg->title);
        k = page_pos(&n);
        sr_add("page");
        sr_pos(k,n);
        if (pg->graph == GR_USER) {
            char b[16];
            if (up_used(ui.uslot)) { up_name(ui.uslot,b); sr_add(b); }
            else sr_add("empty");
        }
    }
    sr_track();
    return 1;
}

static void sr_status(uint32_t pat)
{
    sr_text[0]=0;
    sr_add(song.playing ? "Play" : "Stop");
    if (song.rec) sr_add("Recording");
    sr_pattern(pat);
    sr_add("Tempo");
    sr_num(song.g[G_BPM]);
    sr_add("bpm octave");
    sr_num(song.octave);
    if (ui.menu==1) {
        uint16_t color;
        uint32_t sec=mi_sec(ui.menu_sel);
        for (uint32_t j=MS_FIRST[sec];j<MS_FIRST[sec+1];j++) {
            if (j==ui.menu_sel) continue;
            sr_add("knob");
            sr_num(mi_row(j)+1);
            sr_add(MI_NAME[j]);
            sr_add(mi_value(j,&color));
        }
    } else if (on_song_page() && song_library_open) {
        sr_num(song_library_free());
        sr_add("KiB free");
    } else if (ui.layer == LY_STEP || (!ui.menu && cur_page()->scope == SC_STEP) ||
        (on_drum_page() && !drum_page)) {
        uint32_t start = (ui.layer == LY_STEP ? ui.step_page : (on_drum_page()?drum_cursor:ui.cursor)/16)*16;
        sr_add("Steps on");
        for (uint32_t i=start; i<start+16 && i<trk_len(TSEL); i++)
            if (is_drum(TSEL) ? dstep_has(&TSEL->dstep[i],ui.layer==LY_STEP ? pen_lane : drum_lane) : step_is_on(TSEL,i)) sr_num(i+1);
    }
    if (!ui.menu && on_song_page() && arrangement_clock.running) {
        sr_add("Playing entry");
        sr_num(arrangement_clock.index+1);
        sr_add("bar");
        sr_num(arrangement_clock.bar+1);
    }
    if (ui.msg_t && !sr.pending) sr_add(sr.toast ? sr.message : ui.msg);
    sr_emit(sr_text,0,0);
}

static void sr_frame(uint32_t now)
{
    if (!ann_on()) return;
    if (!usb.config || usb.suspended || now-ann.heard > ANN_GONE_MS) {
        ann.on = ann.later_set = sr.pending = sr.more = 0;
        return;
    }
    if (reader_busy() || so_w-so_r > SXQ-(ANN_MAX+9u)/3u) {
        if (ann.later_set && now-ann.later_t>=ann.later_quiet) ann.where=1;
        return;
    }
    int where = ann_where();
    uint32_t pat = song.playing && live_sec>=0 ? live_sec : song.g[G_SLOT]-1;
    uint32_t mute=0, changed=4, i;
    int dials = sr_screen();
    uint32_t context = str_hash(1,sr_text);
    for (i=0;i<NTRK;i++) mute |= !!trk[i].p[P_MUTE]<<i;
    for (i=0;dials && i<4;i++) {
        uint32_t h = str_hash(1,sr_dials[i]);
        if (h != sr.previous[i] && sr_dials[i][0] && (changed==4 || i==ui.hot_col) &&
            !(cur_page()->scope==SC_GLOBAL && cur_page()->id[i]==G_INFO)) changed=i;
        sr.previous[i]=h;
    }
    if (where || context!=sr.context) {
        for (i=0;dials && i<4;i++) if (sr_dials[i][0]) {
            sr_add(i==0?", K1":i==1?", K2":i==2?", K3":", K4");
            sr_add(sr_dials[i]);
        }
        sr_emit(sr_text,ANN_NOW,where ? 0 : 200);
        sr.more=where;
    } else if (sr.more && changed==4) {
        sr.more=0;
        sr_status(pat);
    } else if (changed<4 && !sr.toggled) {
        sr.more=0;
        sr_emit(sr_dials[changed],ANN_NOW,120);
    }
    sr.toggled=0;
    if (!where) {
        sr_text[0]=0;
        if (sr.playing!=song.playing) sr_add(song.playing ? "Play" : "Stop");
        if (sr.rec!=song.rec) sr_add(song.rec ? "Recording started" : "Recording stopped");
        for (i=0;i<NTRK;i++) {
            if (((sr.mute^mute)|(sr.solo^song.solo))>>i & 1) {
                sr_add("Track");
                sr_num(i+1);
                if ((sr.mute^mute)>>i & 1) sr_add(mute>>i & 1 ? "mute on":"mute off");
                if ((sr.solo^song.solo)>>i & 1) sr_add(song.solo>>i & 1 ? "solo on":"solo off");
            }
        }
        if (*sr_text) sr_emit(sr_text,ANN_NOW,0);
        else if (sr.bpm!=song.g[G_BPM] || sr.octave!=song.octave) {
            if (sr.bpm!=song.g[G_BPM]) { sr_add("Tempo"); sr_num(song.g[G_BPM]); sr_add("bpm"); }
            else { sr_add("Octave"); sr_num(song.octave); }
            sr_emit(sr_text,ANN_NOW,120);
        } else if (pat!=sr.pattern && changed==4) {
            sr_pattern(pat);
            sr_emit(sr_text,0,0);
        }
    }
    sr.context=context;
    sr.mute=mute;
    sr.solo=song.solo;
    sr.playing=song.playing;
    sr.rec=song.rec;
    sr.bpm=song.g[G_BPM];
    sr.octave=song.octave;
    sr.pattern=pat;
    if (!ui.msg_t) sr.toast=0;
    if (sr.pending && !where) {
        uint32_t h=str_hash(1,sr.message);
        if (h!=sr.toast) {
            /* Protect failures and confirmations. Routine feedback remains interruptible. */
            static const char *const warnings[] = {
                "NO ", "NOT ", "ERROR", "FULL", "EMPTY", "STOP ", "AGAIN", "BUSY",
                "DAMAGED", "INVALID", "DROPPED", "NOTHING", "CANCELLED", "RAM ONLY"
            };
            int keep=0;
            for (const char *m=sr.message;*m;m++) {
                if (m!=sr.message && m[-1]!=' ') continue;
                for (i=0;i<sizeof warnings/sizeof *warnings;i++) {
                    const char *w=warnings[i], *a=m;
                    while (*w && *a==*w) { a++; w++; }
                    if (!*w) keep=ANN_KEEP;
                }
            }
            sr_emit(sr.message,ANN_NOW|keep,0);
        }
        sr.toast=h;
        sr.pending=0;
    }
    ann_tick(now);
}
