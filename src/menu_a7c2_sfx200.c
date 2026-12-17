/* MIT License
 * MenuA7C2.mod v4.0: 1:1 Sony A7 IV / A7C II New Vertical Menu Replica for Sony ILCE-7C FW 2.02.
 *
 * Pixel-matched to authentic Sony A7 IV / A7C II UI:
 * - Pure pitch-black top header (Category Name left, Page X/Y right) & bottom bar ([Dial] Page | [MENU] Close).
 * - Col 1 (x=0..56): Full colored Sony category icon blocks (My Menu Gray, Shooting Red,
 *   Movie/Exp Purple, Playback Blue, Network Green, Setup Yellow, Mods Orange) with crisp vector icons.
 * - Col 2 (x=60..280): Colored numbered square badges [1]..[7] + real A7C group names +
 *   SOLID SONY ORANGE (#FF5500) active highlight bar + bottom scroll triangle.
 * - Col 3 (x=284..636): Matte charcoal (#181818), borderless pure-white rows, SOLID SONY ORANGE
 *   focus bar, zero-flash in-place Option Drawer for all Level-2 popups (fixes OK freeze by sending
 *   full PRESS+REL pair + MT_POPUP_SET_ROW), and clean auto-handoff for full sub-screens (Bluetooth, etc.).
 */
#include <stdint.h>

#define A7C2_MAGIC       0x35433741u /* "A7C5" v5 */
#define A7C2_VIS_FLAG    "/tmp_bt/mlv2/a7c2_vis"

#define A7C2_MAX_TABS    7
#define A7C2_PAGE_ROWS   7
#define A7C2_SET_ROWS    7
/* 插件页(mods)里「屏幕校色」的行号（1 基）。装的 mod 顺序变化时要改这里。
 * 2026-12-15 确认：插件行按「名称字节序」排序（不是加载序！）。
 * 2026-12-16 FW2.00 卡上 5 行（2.00 原版英文名 + 我们）：
 *   1 A7C II 菜单 / 2 Aspect Crop / 3 Look Picker / 4 屏幕校色 / 5 快门音效
 * 任一 mod 改名都会改变行序，改名后必须重算这里。*/
#define A7C2_SC_ROW      4u
#define A7C2_ICON_PRIMS  6
#define A7C2_PANEL_BYTES 0x200u
#define A7C2_LABEL_BYTES 0x400u

#define HALIGN_LEFT   0x02066025u
#define HALIGN_CENTER 0x02066026u
#define HALIGN_RIGHT  0x02066027u
#define FONT_SONY_CJK 0x02076000u
#define FONT_SONY_ENG 0x02066005u

/* ===== Sony ILCE-7C FW 2.00 (39119_05.2021111501) 地址表 =====
 * 库基址（参考布局）：libObj 0x05d00000 / viewUnified2 0x155e6000 / CautionConfig 0x17000000
 * 来源：
 *   - 导出符号：build/fw200/syms_*.csv（机身 .dynsym）
 *   - 非导出：与 2.00 原版 MenuTouchFull/ScreenCal 的 RLC1 逐条对位
 *             （build/fw200/map_v200_v203.txt） + 反汇编
 */
#define LIBOBJ_REF_BASE     0x05d00000u
#define FN_OP_NEW           (LIBOBJ_REF_BASE + 0x001084d1u)   /* operator new(16) [MTF +0x150] */
#define FN_EV_CTOR          (LIBOBJ_REF_BASE + 0x00898b11u)   /* Event::Event(ulong,uchar,uchar) */
#define FN_EVMGR_PUSH       (LIBOBJ_REF_BASE + 0x0089a0bdu)   /* EventManager::push(Event*,bool) */
#define FN_EVMGR_SLOT       (LIBOBJ_REF_BASE + 0x01488ea0u)   /* 0x07188000+0xea0: EventManager 单例槽 */
#define FN_VIEW_MGR_SLOT    (LIBOBJ_REF_BASE + 0x01488fdcu)   /* 0x07188000+0xfdc: ViewManager 槽 */

#define FN_WIDGET_CTOR      (LIBOBJ_REF_BASE + 0x006192edu)   /* Widget::Widget() */
#define FN_PANEL_CTOR       (LIBOBJ_REF_BASE + 0x00435ff9u)   /* GEN_Panel::GEN_Panel() */
#define FN_LABEL_CTOR       (LIBOBJ_REF_BASE + 0x003e8aa9u)   /* GEN_Label::GEN_Label() */
#define FN_WIDGET_SET_LAYER (LIBOBJ_REF_BASE + 0x0061924du)   /* Widget::setLayerID(const ID&) */
#define FN_WIDGET_SET_POS   (LIBOBJ_REF_BASE + 0x0061919du)   /* Widget::setLocalPos(const Vector2&) */
#define FN_WIDGET_SET_COLOR (LIBOBJ_REF_BASE + 0x006191d5u)   /* Widget::setFilterColor(const CColor&) */
#define FN_WIDGET_SET_SCALE (LIBOBJ_REF_BASE + 0x006191f1u)   /* Widget::setLocalScale(const Vector2&) */
#define FN_PANEL_SET_SIZE   (LIBOBJ_REF_BASE + 0x0043643bu)   /* GEN_Panel::setSize(float,float) */
#define FN_PANEL_SET_COLOR  (LIBOBJ_REF_BASE + 0x00435f31u)   /* GEN_Panel::setColorDirect(const CColor&) */
#define FN_PANEL_SET_ESIZE  (LIBOBJ_REF_BASE + 0x0043641fu)   /* GEN_Panel::setEdgeSize(float,float) */
#define FN_PANEL_SET_ECOLOR (LIBOBJ_REF_BASE + 0x00435efbu)   /* GEN_Panel::setEdgeColorDirect(const CColor&) */
#define FN_LABEL_SET_SIZE   (LIBOBJ_REF_BASE + 0x003e90e9u)   /* GEN_Label::setSize(float,float) */
#define FN_LABEL_SET_TEXT   (LIBOBJ_REF_BASE + 0x003e8637u)   /* GEN_Label::setTextDirect(const char*) */
#define FN_LABEL_SET_RESID  (LIBOBJ_REF_BASE + 0x003e946du)   /* GEN_Label::setText(uint32_t) */
#define FN_LABEL_SET_VARIANT (LIBOBJ_REF_BASE + 0x003e85ddu)  /* GEN_Label::setVariantInfo(VariantInfoArray) */
#define FN_LABEL_GET_RESID  (LIBOBJ_REF_BASE + 0x003e861bu)   /* GEN_Label::getText() */
#define FN_LABEL_GET_TEXT   (LIBOBJ_REF_BASE + 0x003e861bu)
#define FN_LABEL_SET_HALIGN (LIBOBJ_REF_BASE + 0x003e86a5u)   /* GEN_Label::setHorizontalAlign(uint32_t) */
#define FN_LABEL_SET_VALIGN (LIBOBJ_REF_BASE + 0x003e87f3u)   /* GEN_Label::setVerticalAlign(WGT_VerticalAlign) */
#define FN_LABEL_SET_FONT   (LIBOBJ_REF_BASE + 0x003e8717u)   /* GEN_Label::setFont(uint32_t) */
#define FN_LAYER_SET_ACTIVE (LIBOBJ_REF_BASE + 0x0061ae6fu)   /* Layer::setActive(bool) */
#define FN_LAYER_SET_CLEAR  (LIBOBJ_REF_BASE + 0x0061ae99u)   /* Layer::setClear(bool) */
#define FN_WGT_SET_ANIMATE  (LIBOBJ_REF_BASE + 0x00632691u)   /* WidgetBase::setAnimate(bool) */
#define FN_WGT_ON_ANIMATE   (LIBOBJ_REF_BASE + 0x00632333u)   /* WidgetBase::onAnimate() */
#define FN_LAYER_MOVE_LAST  (LIBOBJ_REF_BASE + 0x0062d071u)   /* LayerBase::moveLast() */
#define FN_ID_GEN           (LIBOBJ_REF_BASE + 0x0066d49du)   /* ux::core::ID::genID(const char*) */
#define FN_WS_GET_INSTANCE  (LIBOBJ_REF_BASE + 0x0061ca71u)   /* WidgetSystem::sys_getInstance() */
#define FN_WS_CREATE_LAYER  (LIBOBJ_REF_BASE + 0x0061cc89u)   /* WidgetSystem::createLayer(const ID&) */
#define FN_WS_GET_LAYER     (LIBOBJ_REF_BASE + 0x0061e791u)   /* WidgetSystem::getLayer(const ID&) */
#define FN_WS_DESTROY_LAYER (LIBOBJ_REF_BASE + 0x0061e7afu)   /* WidgetSystem 销毁 layer（ScreenCal +0x24c 对位） */
#define FN_LABEL_DTOR       (LIBOBJ_REF_BASE + 0x003e94d9u)   /* GEN_Label::~GEN_Label() */
#define FN_PANEL_DTOR       (LIBOBJ_REF_BASE + 0x00435f69u)   /* GEN_Panel::~GEN_Panel() */
#define FN_WIDGET_DTOR      (LIBOBJ_REF_BASE + 0x006192a9u)   /* Widget::~Widget() D2 */
#define FN_WS_MOUSE_POS     (LIBOBJ_REF_BASE + 0x0061cd59u)   /* WidgetSystem::getMousePosInFramebuffer */
#define FN_WS_MOUSE_STATE   (LIBOBJ_REF_BASE + 0x0061cd85u)   /* WidgetSystem::getMouseState */
#define FN_WGT_LOOKUP       (LIBOBJ_REF_BASE + 0x005f7273u)   /* WidgetLayouter::getWidget(u32,u32,u32,ErrorCode&) */
#define FN_WGT_INH_MODE     (LIBOBJ_REF_BASE + 0x00632555u)   /* WidgetBase::inhMode() */
#define FN_WGT_SET_DISP     (LIBOBJ_REF_BASE + 0x00433f45u)   /* LayoutableWidgetBase::setDispState(bool) */
#define FN_ELEM_SET_VISIBLE (LIBOBJ_REF_BASE + 0x0062d431u)   /* gfxeng::Element::setVisible(bool)（Widget 的 Element 子对象在 +0x30） */

#define VU2_REF_BASE        0x155e6000u
#define MT_VT_MENU_TAB      (VU2_REF_BASE + 0x00b70e50u)      /* 2.00 = 0x16156e50 (MTF +0x104) */
#define MT_VT_VIEW_SETTING  (VU2_REF_BASE + 0x00b132c0u)      /* 2.00 = 0x160f92c0 (MTF +0x74) */
#define MT_MENU_BINDING     (VU2_REF_BASE + 0x007fa02du)      /* 2.00 = 0x15de002d (MTF +0x10a4) */
#define MT_MENU_REFRESH     (VU2_REF_BASE + 0x007fa719u)      /* 2.00 = 0x15de0719 (MTF +0x10a8) */
#define MT_MENU_REFRESH_TAB (VU2_REF_BASE + 0x007fa971u)      /* 推断：2.03 同区函数间距 0x258，REFRESH+0x258 */
#define MT_MENU_MAIN_STATE  (VU2_REF_BASE + 0x007f90f5u)      /* 2.00 = 0x15ddf0f5 (MTF +0x110) */
#define MT_POPUP_OPEN       (VU2_REF_BASE + 0x007e26f1u)      /* 2.00 = 0x15dc86f1 (MTF +0x10c) */
#define MT_POPUP_CANCEL     (VU2_REF_BASE + 0x007fa4d9u)      /* 2.00 = 0x15de04d9 (MTF +0xbd0) */
#define MT_POPUP_UP         (VU2_REF_BASE + 0x007f9f47u)      /* 2.00 = 0x15ddff47 setPopupPrev */
#define MT_POPUP_DOWN       (VU2_REF_BASE + 0x007f9f71u)      /* 2.00 = 0x15ddff71 setPopupNext */
#define MT_POPUP_SET_ROW    (VU2_REF_BASE + 0x007e3aa1u)      /* 2.00 = 0x15dc9aa1 (MTF +0xbc0) */
#define MT_POPUP_CONFIRM    (VU2_REF_BASE + 0x007e2f1bu)      /* 2.00 = 0x15dc8f1b (MTF +0xbcc) */
#define MT_POPUP_GET_COUNT  (VU2_REF_BASE + 0x007e2f75u)      /* 2.00 = 0x15dc8f75 (MTF +0xbb0) */
#define MT_FN_EXISTS        (VU2_REF_BASE + 0x004a15d1u)      /* getFnMenuExistenceStatus */
#define MT_MOVIE_MODE       (VU2_REF_BASE + 0x004a173du)      /* getMovieModeStatus：当前是否在电影模式 */
#define MT_MOV_REC_STS      (VU2_REF_BASE + 0x00479cbcu)      /* CmnRecUtil::getMovRecSts：-1/0 拍照，1 电影模式，2 录制中 */

#define CC_REF_BASE         0x17000000u
#define MT_VT_SETTING_NODE  (CC_REF_BASE + 0x00ea7fd8u)       /* _ZTV18CmnViewSettingNode+8 */
#define MT_NODE_SEL_INDEX   (CC_REF_BASE + 0x00ac7065u)       /* getSRNumSelectedItem(int&) */
#define MT_NODE_IDX_CHILD   (CC_REF_BASE + 0x00ac7001u)       /* getSubItemBySRNum(int, CmnViewSettingNode**) */
#define MT_NODE_SET_SEL_IDX (CC_REF_BASE + 0x00ac7537u)       /* setItemSelectedBySRNum(int) */
#define MT_NODE_HAS_SUB_SR  (CC_REF_BASE + 0x00ac7473u)       /* hasSubItemBySRNum(int) */

#define KEY_ENTER_PRESS     0x15010042u
#define KEY_ENTER_REL       0x15010041u
#define KEY_UP_PRESS        0x15010052u
#define KEY_UP_REL          0x15010051u
#define KEY_DOWN_PRESS      0x15010062u
#define KEY_DOWN_REL        0x15010061u
#define KEY_RIGHT_PRESS     0x15010072u
#define KEY_RIGHT_REL       0x15010071u
#define KEY_LEFT_PRESS      0x15010082u
#define KEY_LEFT_REL        0x15010081u
#define KEY_WHEEL_CW        0x15010092u
#define KEY_WHEEL_CCW       0x150100a2u
#define KEY_MENU_PRESS      0x150100f2u
#define KEY_MENU_REL        0x150100f1u
#define KEY_FN_PRESS        0x15010192u
#define KEY_FN_REL          0x15010191u
#define KEY_PLAY_PRESS      0x150100e2u
#define KEY_PLAY_REL        0x150100e1u
/* v33：A7C 快门按键。固件键映射表把原始键码 0x2/0x1d2/0x1c000003 映射到事件基址
 * 0x15010010（不是其他机型的 0x...20/0x...30，那两个在 A7C 上是 MOVIE/C1）。
 * InputService 统一编码：半按 S1 按下 = base+2，全按 S2 按下 = base+4，松开 = base+1。*/
#define KEY_SHUTTER_REL     0x15010011u
#define KEY_SHUTTER_HALF    0x15010012u
#define KEY_SHUTTER_FULL    0x15010014u

enum {
    PNL_BG = 0,
    PNL_COL2_BG = 1,
    PNL_COL3_BG = 2,
    PNL_DIV23 = 3,
    PNL_MORE_DOWN = 4,       /* small white bottom indicator in Col 2 */
    PNL_BTN_CLASSIC = 5,
    PNL_BTN_CLOSE = 6,
    PNL_BTN_FN = 7,                                            /* v23: bottom-center quick Fn button */
    PNL_TAB0 = 8,                                              /* 8..14  (7 colored square icon blocks) */
    PNL_ICON0 = 15,                                            /* 15..56 (7 * 6 = 42 crisp white icon primitives) */
    PNL_PAGE0 = PNL_ICON0 + A7C2_MAX_TABS * A7C2_ICON_PRIMS,   /* 57..63 (7 page rows) */
    PNL_PBADGE0 = PNL_PAGE0 + A7C2_PAGE_ROWS,                  /* 64..70 (7 colored numbered badges [1]..[7]) */
    PNL_ROW0 = PNL_PBADGE0 + A7C2_PAGE_ROWS,                   /* 71..77 (7 setting/option rows) */
    A7C2_NUM_PANELS = PNL_ROW0 + A7C2_SET_ROWS                 /* 78 total panels */
};

enum {
    LBL_TOP_CAT = 0,         /* Top-left: "Shooting" / "Exposure/Color" / etc. */
    LBL_TOP_CNT = 1,         /* Top-right: "2/14" */
    LBL_BOT_CLASSIC = 2,     /* Bottom-left: "Classic" or "< Back" */
    LBL_BOT_CLOSE = 3,       /* Bottom-right: "\u5173\u95ed\u83dc\u5355" */
    LBL_BOT_FN = 4,          /* Bottom-center: quick Fn button / hint */
    LBL_PNUM0 = 5,           /* 5..11  (7 badge numbers "1".."14") */
    LBL_PAGE0 = 12,          /* 12..18 (7 real Sony group names) */
    LBL_ROW_NAME0 = 19,      /* 19..25 (7 setting/option names) */
    LBL_ROW_VAL0 = 26,       /* 26..32 (7 setting values / active mark) */
    A7C2_NUM_LABELS = 33
};

#define HIT_NONE        -1
#define HIT_BTN_CLASSIC -2
#define HIT_BTN_CLOSE   -3
#define HIT_BTN_FN      -4
#define HIT_TAB_BASE    100
#define HIT_PAGE_BASE   200
#define HIT_ROW_BASE    300

typedef void (*ctor_fn)(void *);
typedef void (*unary_fn)(void *);
typedef void (*bool_fn)(void *, int);
typedef void (*layer_id_fn)(void *, const uint32_t *);
typedef void (*vec2_fn)(void *, const float *);
typedef void (*size_fn)(void *, float, float);
typedef void (*text_fn)(void *, const char *);
typedef void (*u32_fn)(void *, uint32_t);
typedef void (*variant_fn)(void *, const void *);
typedef uint32_t (*get_u32_fn)(void *);
typedef void (*color_fn)(void *, const unsigned char *);
typedef uint32_t (*id_fn)(const char *);
typedef void *(*ws_inst_fn)(void);
typedef void *(*create_layer_fn)(void *, const uint32_t *);
typedef void (*mouse_pos_fn)(const void *, unsigned char, short *, short *);
typedef int (*mouse_state_fn)(const void *, unsigned char, unsigned char);

/* FW2.00 首版：不挂钩（2.00 的 EventQueue::push 地址尚未定位）。
 * 硬件键继续作用于被我们遮住的原生菜单 —— 我们的界面读的就是原生节点，
 * 所以方向键/确认键仍然能带着原生选中项走，界面会跟着变。触屏走 tick 轮询，不依赖钩子。
 * a7c2_evq_push_hook 保留空壳，仅作编译占位。 */

struct a7c2_timespec {
    long tv_sec;
    long tv_nsec;
};

#include "og_patch200.h"
#define OG_HD_MAX      8u
struct a7c2_state {
    uint32_t magic;
    int32_t  attached;
    int32_t  visible;
    int32_t  classic_bypass;
    uint32_t tid;
    uint32_t last_tick_ms;
    uint32_t cooldown_until;
    uint32_t pass_key;
    uint32_t pass_id;
    uint32_t pass_until_ms;
    uint32_t hidden_menu;     /* Non-zero while Sony's old PAS_MenuListTab is shifted offscreen */
    uint32_t shown_vpg;       /* v22: 最近一次真正绘制到屏幕的插件虚拟页（1/3/4/5），防 vpg 被重置后点错原生行 */
    uint32_t need_rehide;     /* 1 = next draw must re-assert old menu hidden + custom layer top */
    int32_t  focus_col;       /* 0 = Col1 Icons, 1 = Col2 Groups, 2 = Col3 Settings, 3 = Option Drawer */
    int32_t  pending_v;
    int32_t  pending_h;
    uint32_t pending_ok;
    uint32_t pending_menu;
    uint32_t pending_fn;      /* v30: 物理 Fn 键按下 → 切下一个顶层页签 */
    uint32_t fn_key_ms;       /* v23: 未知键去抖（按下/抬起成对到达只翻一次） */
    uint32_t last_mode;       /* 1 = main, 2 = popup */
    uint32_t last_tab;
    uint32_t last_page;
    uint32_t last_row;
    uint32_t last_pages_cnt;
    uint32_t last_rows_cnt;
    uint32_t last_pop_top;
    uint32_t last_pop_sel;
    uint32_t last_pop_tot;
    int32_t  last_focus_col;
    int32_t  in_sub;          /* 0 = normal, 1 = waiting 70ms to see popup vs sub-screen, 2 = hidden for sub-screen */
    uint32_t sub_enter_ms;
    uint32_t sub_orig_val;
    uint32_t sub_resume_ms;
    int32_t  page_scroll;
    int32_t  pressed_hit;
    uint32_t touching;
    int32_t  touch_hit;
    uint32_t touch_cancelled;
    uint32_t last_touch_state;
    uint32_t drag_mode;
    int32_t  drag_x0;
    int32_t  drag_y0;
    int32_t  drag_last_y;
    int32_t  drag_accum;
    void    *system;
    void    *layer;
    void    *ticker_layer;
    uint32_t layer_id;
    uint32_t ticker_layer_id;
    uintptr_t orig_ticker_vptr;
    uintptr_t vtable[42];
    uint8_t  panels[A7C2_NUM_PANELS][A7C2_PANEL_BYTES];
    uint8_t  ticker_buf[A7C2_PANEL_BYTES];
    uint8_t  labels[A7C2_NUM_LABELS][A7C2_LABEL_BYTES];
    uint32_t lbl_var_sig[A7C2_NUM_LABELS];   /* v29: 已复制的 VariantInfoArray 内容签名 */
    char     top_cnt[16];
    char     pnum_txt[A7C2_PAGE_ROWS][4];
    char     page_fb[A7C2_PAGE_ROWS][20];

    /* ---- 快门音面板状态（新增，放尾部：不影响原有字段偏移）---- */
    uint32_t vpg;           /* 插件页当前页：1=插件 2=快门音 3=对焦包围 4=超采 */
    uint32_t cine_tier;     /* Cine422 码率档 0..3（100/150/200/240M，仅 mode 0 生效） */
    uint32_t cine_gop;      /* Cine422 GOP 0=ShortN 1=Short 2=Stock */
    uint32_t ui_sel;        /* 页2/3 里当前选中的行（按键用） */
    uint32_t mv_at_ms;      /* 触摸确认后补刷的时间点（静音拍摄显示滞后）*/
    uint32_t mv_row;        /* 要补刷的行号 */
    uint32_t sfx_muted;     /* 缓存：/tmp/jiritsu/sfx_off 存在 */
    uint32_t sfx_has_sd;    /* 缓存：sfx_cur 非空 */
    uint32_t sfx_vol;       /* 缓存：0/1/2 */
    uint32_t sfx_dirty;     /* 需要重读缓存 */
    uint32_t trace_cnt;     /* 逐帧埋点计数（调试用） */
    uint32_t trace_ev;      /* 事件埋点计数（按键/补刷，不跟逐帧抢额度）*/
    uint32_t got_last;      /* GOT 去重 */
    uint32_t guard_until;   /* 切页签后的防闪窗口 */
    char     sfx_name[28];  /* 当前选中的 SD 音效名 */
    char     sfx_txt[40];   /* 折叠行显示文本（快门音·xxx） */
    char     ui_title[40];  /* 面包屑标题 */
    uint32_t bkt_n;         /* 对焦包围：张数 */
    uint32_t bkt_step;      /* 对焦包围：步进档 1..7 */
    uint32_t bkt_wait;      /* 对焦包围：间隔 ms */
    uint32_t bkt_delay;     /* 对焦包围：倒计时 ms */
    /* ---- 对焦包围执行器状态（必须在 bss 里跑：mod 不允许 .data）---- */
    uint32_t bk_run;        /* 1 = 执行中 */
    uint32_t bk_ph;         /* 0..3 相位 */
    uint32_t bk_n;          /* 已拍张数 */
    uint32_t bk_due;        /* 下一步时间点 */
    uint32_t hb_sec;        /* 埋点：上一次心跳的秒数 */
    uint32_t sc_row;        /* 插件页里「屏幕校色」的行号（1 基，运行时按行名文本识别；0=没找到） */
    /* ---- v5：触屏滑杆 + 滑动 Fn 面板 ---- */
    uint32_t fn_open;       /* 1 = 快捷 Fn 面板打开 */
    uint32_t drag_row;      /* 滑杆所在行（对焦包围页 0..3） */
    /* ---- v13：Cine 扩展页（去拜耳 DCV / 录像降噪 NR）---- */
    uint32_t dcv_on;        /* 1 = 去拜耳 50% 已挂载 */
    uint32_t nr_off;        /* 1 = 录像降噪已关 */
    uint32_t nr_active;     /* 运行期：1 = 已重定向（需要还原） */
    uint32_t nr_saved0;     /* 工作块 [0..3] 原值 */
    uint32_t nr_saved4;     /* 工作块 [4..7] 原值 */
    uint32_t cs_live_va;    /* 重定向后的 CS 指针值 */
    /* ---- v14：6K-1080 超采（HD1080 9 位点中的 2.00 可用位点 + 运行期 YC 池扫描）---- */
    uint32_t k6_on;
    /* ---- v17: OpenGate 3:2（全高 4036 行读出；squeezed 16:9 容器）---- */
    uint32_t og_on;         /* 1 = 已应用 OpenGate 补丁 */
    uint32_t og_arm_ms;     /* 两步确认：第一次点击的时间戳（0=未布防） */
    uint32_t og_err;        /* 最近一次 og_apply 预检/写入失败标记 */
    uint32_t og_guard_pa;   /* S-Ele guard 对象字节的物理地址 */
    uint32_t og_guard_old;  /* 修改前的 guard 字节 */
    uint32_t og_rt_n;       /* 运行期 rt_t18 匹配条数（诊断） */
    uint32_t og_pair_n;     /* 运行期 timing pair 匹配条数（诊断） */
    /* ---- v18: 1080p OpenGate（HD24 驱动列/时序别名到 4K24 全高读出）---- */
    uint32_t og_mode;       /* 1=4K24 OpenGate, 2=1080p(HD24) OpenGate */
    uint32_t og_req;        /* 延迟执行请求: 1=准备开启, 2=准备关闭 (在 tick 安全点执行) */
    uint32_t og_req_mode;   /* 请求对应的模式 */
    uint32_t og_pend_mode;  /* 两步确认中的目标模式 */
    uint32_t og_hd_n;       /* 运行期 HD24 描述符已记录条数 */
    uint32_t og_hd_pa[OG_HD_MAX];   /* 运行期 HD24 描述符物理地址 */
    uint32_t og_hd_old10[OG_HD_MAX];
    uint32_t og_hd_old18[OG_HD_MAX];
    uint32_t og_hd_old24[OG_HD_MAX];
    uint32_t og_hd_pair_n;  /* 运行期 HD24 timing pair 已记录条数 */
    uint32_t og_hd_pair_pa[OG_HD_MAX];
    /* ---- v16: 菜单关闭防抖（原生刷新瞬间 mode 会短暂为 0，避免闪回旧菜单）---- */
    uint32_t close_seen_ms;
    /* ---- v24: 诊断/提示（追加在结构体尾部）---- */
    uint32_t dcv_err;        /* 去拜耳失败码 0=无 1..7=r/w/e/v/x/f/? */
    uint32_t notice_until;   /* 原生二级页拦截提示到期时间 */
    uint32_t notice_row;     /* 触发提示的行号（诊断） */
    /* ---- v25：原生二级/多级页面接入新菜单（全宽新 UI，不再跳回老菜单）---- */
    uint32_t cur_page_node;   /* 当前主列表第 3 列节点（用于取 row 的子节点） */
    uint32_t sub_active;      /* 1 = 正在用新 UI 显示原生下级页面 */
    uint32_t sub_node;        /* 当前显示的原生节点（它的子项就是当前页的行） */
    uint32_t sub_depth;       /* 1..4 */
    uint32_t sub_stack[4];    /* 各级节点 */
    uint32_t sub_title_stack[4]; /* 各级标题（行名资源 ID） */
    uint32_t sub_enter_node;  /* 按下行时记录的该行子节点 */
    uint32_t sub_pressed_rid; /* 刚按下行的名称资源 ID */
    uint32_t sub_orig_name0;  /* 按下前第一行的名称资源 ID（检测原生是否换了行集） */
    uint32_t sub_pop_title_rid; /* 弹窗打开时的父行标题 */
    uint32_t sub_wait_ms;     /* 等待原生处理 Enter 的起始时间（0=空闲） */
    uint32_t sub_wait_node;   /* 若是进入更深一级，将切换到的节点 */
    uint32_t sub_wait_title;  /* 更深一级标题 */
    uint32_t sub_wait_name0;  /* 按下时第一行名称 */
    uint32_t sub_redraw_until;/* 过渡期强制重绘截止时间 */
    uint32_t sub_miss_ms;     /* 菜单瞬间不可见的起点 */
    /* ---- v26：Windows 级底层修复（原生菜单位置延迟恢复 / OpenGate 过渡保持）---- */
    uint32_t restore_after_ms;/* 隐藏层后延迟恢复原生菜单位置的时间点（防关闭闪回） */
    uint32_t og_hold_until;   /* OpenGate 应用后强制保持覆盖层的截止时间 */
    /* ---- v28：OpenGate 安全应用/原生菜单重开 ---- */
    uint32_t og_reopen_at;    /* 应用后原生菜单若被视频表刷新关掉，定时发 MENU 重开 */
    uint32_t og_reopen_tries;
    /* ---- v30：按键状态机重建 + variant 复制节流 ---- */
    uint32_t pending_play;    /* Play 键按下：干净退出菜单后延时切回放 */
    uint32_t play_phase;      /* 1 = 等待注入原生 Play */
    uint32_t play_at_ms;      /* 注入 Play 的时间点 */
    uint32_t last_var_ms;     /* 上一次 variant 深拷贝时间（节流） */
    /* ---- v33：菜单内快门退出（轻按 S1 / 全按 S2 → 干净关菜单回拍摄界面）---- */
    uint32_t pending_shutter_exit; /* 1 = 钩子收到快门按下，待 tick 清理并关闭菜单 */
    uint32_t shutter_guard_until;  /* 退出这一轮快门的后续事件吞到松键/超时为止 */
    uint32_t exit_hold_until;      /* 关菜单过渡期：保持覆盖层隐藏、原生菜单屏外 */
    uint32_t shutter_rel_seen;     /* 本次快门已松开（快速轻点：tick 关菜单前就收到 release） */
    uint32_t exit_retry_at;        /* 弹出选项抽屉时第一次 MENU 只关抽屉，定时补发关菜单 */
    uint32_t exit_retries;         /* 快门退出时剩余补关次数 */
    /* ---- v31：交互体感优化（绘制缓存 / 文本缓存 / 拖动节流 / 去除冷却锁）---- */
    uint32_t pnl_xy[A7C2_NUM_PANELS];      /* 上次 setPos 的 x,y（int16 打包） */
    uint32_t pnl_wh[A7C2_NUM_PANELS];      /* 上次 setSize 的 w,h（int16 打包） */
    uint32_t pnl_fill[A7C2_NUM_PANELS];    /* 上次填充色指针 */
    uint32_t pnl_edge[A7C2_NUM_PANELS];    /* 上次描边色指针 */
    uint32_t pnl_ew[A7C2_NUM_PANELS];      /* 上次描边宽度 float 位模式 */
    uint32_t lbl_xy[A7C2_NUM_LABELS];      /* 上次 setPos 的 x,y（int16 打包） */
    uint32_t lbl_szw[A7C2_NUM_LABELS];     /* 上次 setSize 的宽 float 位模式 */
    uint32_t lbl_szh[A7C2_NUM_LABELS];     /* 上次 setSize 的高 float 位模式 */
    uint32_t lbl_scale[A7C2_NUM_LABELS];   /* 上次 setScale 的 float 位模式 */
    uint32_t lbl_tint[A7C2_NUM_LABELS];    /* 上次 tint 指针 */
    uint32_t lbl_txt_sig[A7C2_NUM_LABELS]; /* 文本缓存：0=未知；<0x40000000=资源 ID；>=0x80000000=文本哈希 */
    uint32_t drag_draw_ms;                 /* 滑杆拖动最近一次重绘时间（节流） */
    uint32_t frame_now_ms;                 /* v31：本 tick 时间戳缓存，绘制热路径不再反复 clock_gettime */
};

_Static_assert(sizeof(struct a7c2_state) <= 81920u, "a7c2_state fits --bss 81920");

extern uint8_t __smod_bss[] __attribute__((visibility("hidden")));
#define A7C2_STATE ((volatile struct a7c2_state *)__smod_bss)

/* Authentic Sony A7 IV / A7C II exact pitch-black & Sony-Orange palette (matched to Photo 2!) */
static const unsigned char C_TRANSPARENT[4] = {  0,   0,   0,   0};
static const unsigned char C_BLACK[4]       = {  0,   0,   0, 255};
static const unsigned char C_COL2_BG[4]     = { 16,  16,  18, 255};
static const unsigned char C_COL3_BG[4]     = { 24,  24,  26, 255};
static const unsigned char C_DIV[4]         = { 48,  48,  52, 255};
static const unsigned char C_SONY_ORANGE[4] = {240,  94,  18, 255}; /* Exact Sony A7 IV / A7C II focus bar! */
static const unsigned char C_ROW_SEL[4]     = { 46,  46,  52, 255}; /* Selected but unfocused column */
static const unsigned char C_ROW_PRESS[4]   = { 72,  72,  80, 255};
static const unsigned char C_BTN_EDGE[4]    = {110, 110, 118, 255};
static const unsigned char C_WHITE[4]       = {255, 255, 255, 255};
static const unsigned char C_SOFT[4]        = {220, 222, 228, 255};
static const unsigned char C_DIM[4]         = {120, 122, 130, 255};
static const unsigned char C_VAL[4]         = {180, 220, 255, 255};
static const unsigned char C_OK[4]          = { 96, 224, 140, 255};
static const unsigned char C_WARN[4]        = {255, 178,  72, 255};
static const unsigned char C_ERR[4]         = {255,  96,  96, 255};

/* Authentic Sony A7 IV / A7C II vertical rail order -> real A7C tabs (1..7) */
const uint8_t RAIL_TO_TAB[A7C2_MAX_TABS] = { 6u, 1u, 2u, 4u, 3u, 5u, 7u };

/* Active (bright) & Idle (deep-tinted) Sony A7 IV / A7C II category square colors */
static const unsigned char C_RAIL_BRIGHT[A7C2_MAX_TABS][4] = {
    { 92,  96, 104, 255}, /* 0: My Menu (Gray) */
    {228,  56,  38, 255}, /* 1: Shooting (Sony Red) */
    {132,  56, 178, 255}, /* 2: Exposure/Movie (Sony Purple) */
    { 36, 108, 212, 255}, /* 3: Playback (Sony Blue) */
    { 32, 146,  92, 255}, /* 4: Network (Sony Green) */
    {196, 144,  24, 255}, /* 5: Setup (Sony Gold/Yellow) */
    {236, 102,  24, 255}  /* 6: Mods (Sony Orange) */
};

static const unsigned char C_RAIL_IDLE[A7C2_MAX_TABS][4] = {
    { 24,  24,  26, 255}, /* 0: My Menu */
    { 54,  18,  16, 255}, /* 1: Shooting */
    { 40,  18,  56, 255}, /* 2: Exposure/Movie */
    { 16,  32,  62, 255}, /* 3: Playback */
    { 14,  44,  28, 255}, /* 4: Network */
    { 56,  42,  12, 255}, /* 5: Setup */
    { 56,  28,  12, 255}  /* 6: Mods */
};

static const char RAIL_TITLES[A7C2_MAX_TABS][16] = {
    "\u6211\u7684\u83dc\u5355", "\u62cd\u6444", "\u66dd\u5149/\u89c6\u9891", "\u56de\u653e", "\u7f51\u7edc", "\u8bbe\u7f6e", "\u63d2\u4ef6"
};

/* Real Sony A7C FW 2.02 group names for Col 2 (replaces "Page 01..14" with real Sony names!) */
static const char T1_NAMES[14][18] = {
    "\u5f71\u50cf\u8d28\u91cf1", "\u5f71\u50cf\u8d28\u91cf2", "\u6a21\u5f0f/\u9a71\u52a8", "\u9a71\u52a8/\u95f4\u9694",
    "\u5bf9\u71261", "\u5bf9\u71262", "\u9762\u90e8/\u773c\u90e8", "\u66dd\u51491", "\u66dd\u51492", "\u66dd\u51493",
    "\u95ea\u5149\u706f", "\u8272\u5f69/\u767d\u5e73\u8861", "\u5bf9\u7126\u8f85\u52a9", "\u62cd\u6444\u8f85\u52a9"
};
static const char T2_NAMES[10][18] = {
    "\u89c6\u98911", "\u89c6\u98912", "\u89c6\u98913", "\u5feb\u95e8/\u9632\u6296",
    "\u53d8\u7126", "\u663e\u793a/\u56de\u770b1", "\u663e\u793a/\u56de\u770b2",
    "\u81ea\u5b9a\u64cd\u4f5c1", "\u81ea\u5b9a\u64cd\u4f5c2", "\u81ea\u5b9a\u64cd\u4f5c3"
};
static const char T3_NAMES[4][18] = {
    "\u624b\u673a/\u7535\u8111", "\u84dd\u7259/Wi-Fi", "\u7f51\u7edc3", "\u7f51\u7edc4"
};
static const char T4_NAMES[4][18] = {
    "\u56de\u653e1", "\u56de\u653e2", "\u56de\u653e3", "\u56de\u653e4"
};
static const char T5_NAMES[7][18] = {
    "\u4eae\u5ea6/\u663e\u793a", "\u7535\u6e90/\u97f3\u9891", "USB/HDMI", "\u89e6\u6478/\u8f6c\u76d8",
    "\u5b58\u50a8/\u683c\u5f0f\u5316", "\u6587\u4ef6/\u6587\u4ef6\u5939", "\u65f6\u949f/\u7248\u672c"
};

static const char *get_real_group_name(uint32_t tab1, uint32_t page0, char *fb) {
    if (tab1 == 1u && page0 < 14u) return T1_NAMES[page0];
    if (tab1 == 2u && page0 < 10u) return T2_NAMES[page0];
    if (tab1 == 3u && page0 < 4u)  return T3_NAMES[page0];
    if (tab1 == 4u && page0 < 4u)  return T4_NAMES[page0];
    if (tab1 == 5u && page0 < 7u)  return T5_NAMES[page0];
    if (tab1 == 6u) {
        fb[0] = 'M'; fb[1] = 'y'; fb[2] = ' '; fb[3] = 'M'; fb[4] = 'e'; fb[5] = 'n'; fb[6] = 'u'; fb[7] = ' ';
        fb[8] = (char)('1' + (page0 < 9u ? page0 : 8u)); fb[9] = '\0';
        return fb;
    }
    fb[0] = 'P'; fb[1] = 'a'; fb[2] = 'g'; fb[3] = 'e'; fb[4] = ' ';
    uint32_t n = page0 + 1u;
    if (n >= 10u) { fb[5] = '1'; fb[6] = (char)('0' + (n - 10u)); fb[7] = '\0'; }
    else { fb[5] = (char)('0' + n); fb[6] = '\0'; }
    return fb;
}

static uint32_t tab_to_rail(uint32_t tab1) {
    for (uint32_t i = 0; i < A7C2_MAX_TABS; i++) {
        if (RAIL_TO_TAB[i] == tab1) return i;
    }
    return 1u;
}

static inline long sc3(long nr, long a0, long a1, long a2) {
    register long r0 __asm__("r0") = a0;
    register long r1 __asm__("r1") = a1;
    register long r2 __asm__("r2") = a2;
    register long r7 __asm__("r7") = nr;
    __asm__ volatile("svc 0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r7) : "memory", "cc");
    return r0;
}

static uint32_t current_tid(void) { return (uint32_t)sc3(224, 0, 0, 0); }

/* v13：DCV / NR 需要 5、6 参数的 syscall（mount=5参、mmap2=6参） */
static inline long sc5(long nr, long a0, long a1, long a2, long a3, long a4) {
    register long r0 __asm__("r0") = a0;
    register long r1 __asm__("r1") = a1;
    register long r2 __asm__("r2") = a2;
    register long r3 __asm__("r3") = a3;
    register long r4 __asm__("r4") = a4;
    register long r7 __asm__("r7") = nr;
    __asm__ volatile("svc 0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r3), "r"(r4), "r"(r7) : "memory", "cc");
    return r0;
}
static inline long sc6(long nr, long a0, long a1, long a2, long a3, long a4, long a5) {
    register long r0 __asm__("r0") = a0;
    register long r1 __asm__("r1") = a1;
    register long r2 __asm__("r2") = a2;
    register long r3 __asm__("r3") = a3;
    register long r4 __asm__("r4") = a4;
    register long r5 __asm__("r5") = a5;
    register long r7 __asm__("r7") = nr;
    __asm__ volatile("svc 0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r3), "r"(r4), "r"(r5), "r"(r7) : "memory", "cc");
    return r0;
}

static uint32_t now_ms(void) {
    struct a7c2_timespec ts;
    ts.tv_sec = 0;
    ts.tv_nsec = 0;
    if (sc3(263, 1, (long)&ts, 0) != 0) return 0u;
    uint32_t sec_ms = (uint32_t)ts.tv_sec * 1000u;
    uint32_t nsec_ms = (uint32_t)(((uint64_t)(uint32_t)ts.tv_nsec * 4295ull) >> 32);
    return sec_ms + nsec_ms;
}

/* ---- 崩溃埋点：写 /tmp/jiritsu/trace.log（vfat，重启不丢）---- */
#if A7C2_TRACE
static void a7c2_trace_raw(const char *s, unsigned v)
{
    char b[40];
    int i = 0, k;
    static const char hx[] = "0123456789abcdef";
    long fd = sc3(5, (long)"/tmp/jiritsu/trace.log", 0x441, 0644);
    if (fd < 0) return;
    while (s[i] && i < 20) { b[i] = s[i]; i++; }
    b[i++] = ' '; b[i++] = '0'; b[i++] = 'x';
    for (k = 7; k >= 0; k--) b[i++] = hx[(v >> (k * 4)) & 0xFu];
    b[i++] = '\n';
    sc3(4, fd, (long)b, (long)i);
    sc3(6, fd, 0, 0);
}
#endif

static void a7c2_trace(volatile struct a7c2_state *s, const char *tag, unsigned v)
{
#if A7C2_TRACE
    if (!s || s->trace_cnt >= 4000u) return;
    s->trace_cnt++;
    a7c2_trace_raw(tag, v);
#else
    (void)s; (void)tag; (void)v;
#endif
}

/* ---- 快门音控制：纯文件接口，绝不碰原生菜单结构 ---- */
#define SFX_OFF_F   "/tmp/jiritsu/sfx_off"
#define SFX_CUR_F   "/tmp/jiritsu/sfx_cur"
#define SFX_CFG_F   "/tmp/jiritsu/sfx_cfg"
#define SFX_LIST_F  "/tmp/jiritsu/sfx_list.txt"
#define SFX_WR      577
#define SFX_MODE    0644

static int sfx_file_exists(const char *p)
{
    long fd = sc3(5, (long)p, 0, 0);
    if (fd < 0) return 0;
    sc3(6, fd, 0, 0);
    return 1;
}

static int sfx_read_cur(char *out, int cap)
{
    long fd, n;
    int i = 0;
    if (!out || cap < 2) return 0;
    out[0] = '\0';
    fd = sc3(5, (long)SFX_CUR_F, 0, 0);
    if (fd < 0) return 0;
    n = sc3(3, fd, (long)out, (long)((cap - 1 < 27) ? (cap - 1) : 27));
    sc3(6, fd, 0, 0);
    if (n <= 0) { out[0] = '\0'; return 0; }
    while (i < (int)n && out[i] != '\n' && out[i] != '\r') i++;
    out[i] = '\0';
    return i;
}

static void sfx_write_cur(const char *nm)
{
    long fd;
    int n = 0;
    fd = sc3(5, (long)SFX_CUR_F, SFX_WR, SFX_MODE);
    if (fd < 0) return;
    while (nm && nm[n] && n < 27) n++;
    if (n > 0) sc3(4, fd, (long)nm, (long)n);
    sc3(6, fd, 0, 0);
}

static int sfx_get_vol(void)
{
    unsigned char cfg[7];
    long fd, n;
    fd = sc3(5, (long)SFX_CFG_F, 0, 0);
    if (fd < 0) return 2;
    n = sc3(3, fd, (long)cfg, 7);
    sc3(6, fd, 0, 0);
    if (n <= 1) return 2;
    return (cfg[1] > 2u) ? 2 : (int)cfg[1];
}

static void sfx_set_vol(int lv)
{
    unsigned char cfg[7] = {1u, 2u, 0u, 0u, 0u, 0u, 0u};
    long fd;
    fd = sc3(5, (long)SFX_CFG_F, 0, 0);
    if (fd >= 0) { sc3(3, fd, (long)cfg, 7); sc3(6, fd, 0, 0); }
    cfg[0] = 1u;
    cfg[1] = (unsigned char)(lv & 3);
    fd = sc3(5, (long)SFX_CFG_F, SFX_WR, SFX_MODE);
    if (fd < 0) return;
    sc3(4, fd, (long)cfg, 7);
    sc3(6, fd, 0, 0);
}

/* 防闪守卫开关：/tmp/jiritsu/guard 存在=开（默认逻辑），不存在=关（做对照实验用）*/
static uint32_t guard_mode(void)
{
    long fd = sc3(5, (long)"/tmp/jiritsu/guard", 0, 0);
    if (fd < 0) return 0u;
    sc3(6, fd, 0, 0);
    return 1u;
}

/* 静音拍摄显示滞后：补刷策略开关 /tmp/jiritsu/mref（1=行选择抖动 2=补投 ENTER_REL）*/
static uint32_t mref_mode(void)
{
    unsigned char b = 0;
    long fd = sc3(5, (long)"/tmp/jiritsu/mref", 0, 0);
    if (fd < 0) return 0u;
    if (sc3(3, fd, (long)&b, 1) != 1) b = 0;
    sc3(6, fd, 0, 0);
    return (b >= '0' && b <= '9') ? (uint32_t)(b - '0') : 0u;
}

/* 让 payload 立刻重载音效：摸一下 sfx_reload（payload 每 tick 检查并无条件清除） */
static void sfx_reload_now(void)
{
    long fd = sc3(5, (long)"/tmp/jiritsu/sfx_reload", SFX_WR, SFX_MODE);
    if (fd >= 0) sc3(6, fd, 0, 0);
}

static void sfx_toggle(void)
{
    if (sfx_file_exists(SFX_OFF_F)) {
        sc3(10, (long)SFX_OFF_F, 0, 0);
    } else {
        long fd = sc3(5, (long)SFX_OFF_F, SFX_WR, SFX_MODE);
        if (fd >= 0) sc3(6, fd, 0, 0);
    }
}

static int sfx_line(const char *flat, int n, int idx, int *len)
{
    int k = 0, c = 0;
    while (k < n) {
        int s0 = k, e;
        while (k < n && flat[k] != '\n' && flat[k] != '\r') k++;
        e = k;
        while (k < n && (flat[k] == '\n' || flat[k] == '\r')) k++;
        if (e <= s0) continue;
        if ((e - s0) == 1 && flat[s0] == '0') continue;
        if (c == idx) { *len = e - s0; return s0; }
        c++;
    }
    *len = 0;
    return -1;
}

static int sfx_line_cnt(const char *flat, int n)
{
    int k = 0, c = 0;
    while (k < n) {
        int s0 = k, e;
        while (k < n && flat[k] != '\n' && flat[k] != '\r') k++;
        e = k;
        while (k < n && (flat[k] == '\n' || flat[k] == '\r')) k++;
        if (e <= s0) continue;
        if ((e - s0) == 1 && flat[s0] == '0') continue;
        c++;
    }
    return c;
}

static void sfx_cycle(void)
{
    char cur[32];
    char flat[280];
    int n, cnt, idx, len, pos, k, cur_len;
    long fd;
    cur[0] = '\0';
    cur_len = sfx_read_cur(cur, (int)sizeof(cur));
    fd = sc3(5, (long)SFX_LIST_F, 0, 0);
    if (fd < 0) { sfx_write_cur(""); return; }
    n = (int)sc3(3, fd, (long)flat, (long)(sizeof(flat) - 1));
    sc3(6, fd, 0, 0);
    if (n <= 0) { sfx_write_cur(""); return; }
    if (n > (int)sizeof(flat) - 1) n = (int)sizeof(flat) - 1;
    flat[n] = '\0';
    cnt = sfx_line_cnt(flat, n);
    if (cnt <= 0) { sfx_write_cur(""); return; }
    idx = -1;
    for (k = 0; k < cnt; k++) {
        pos = sfx_line(flat, n, k, &len);
        if (pos < 0 || len <= 0) continue;
        if (cur_len > 0 && len == cur_len) {
            int same = 1, j;
            for (j = 0; j < len; j++) {
                if (flat[pos + j] != cur[j]) { same = 0; break; }
            }
            if (same) { idx = k; break; }
        }
    }
    if (idx < 0) pos = sfx_line(flat, n, 0, &len);
    else pos = sfx_line(flat, n, idx + 1, &len);
    if (pos < 0 || len <= 0 || len > 27) { sfx_write_cur(""); return; }
    {
        char nm[28];
        for (k = 0; k < len; k++) nm[k] = flat[pos + k];
        nm[len] = '\0';
        sfx_write_cur(nm);
    }
}

static void sfx_refresh(volatile struct a7c2_state *s)
{
    int i = 0, k = 0;
    static const char pre[] = "\xe5\xbf\xab\xe9\x97\xa8\xe9\x9f\xb3\xc2\xb7"; /* 快门音· */
    static const char bi[]  = "\xe5\x86\x85\xe7\xbd\xae";                          /* 内置 */
    s->sfx_muted = (uint32_t)sfx_file_exists(SFX_OFF_F);
    s->sfx_name[0] = '\0';
    s->sfx_has_sd = (sfx_read_cur((char *)s->sfx_name, (int)sizeof(s->sfx_name)) > 0) ? 1u : 0u;
    s->sfx_vol = (uint32_t)sfx_get_vol();
    while (pre[i] && i < 12) { s->sfx_txt[i] = pre[i]; i++; }
    if (s->sfx_has_sd) {
        while (s->sfx_name[k] && i < 39) { s->sfx_txt[i++] = s->sfx_name[k++]; }
    } else {
        k = 0;
        while (bi[k] && i < 39) { s->sfx_txt[i++] = bi[k++]; }
    }
    s->sfx_txt[i] = '\0';
    s->sfx_dirty = 0u;
}

static void a7c2_trace_ev(volatile struct a7c2_state *s, const char *tag, unsigned v)
{
#if A7C2_TRACE
    if (!s || s->trace_ev >= 3000u) return;
    s->trace_ev++;
    a7c2_trace_raw(tag, v);
#else
    (void)s; (void)tag; (void)v;
#endif
}

static void a7c2_set_vis_flag(int vis) {
    if (vis) {
        long fd = sc3(5, (long)A7C2_VIS_FLAG, 577, 0644);
        if (fd >= 0) sc3(6, fd, 0, 0);
    } else {
        sc3(10, (long)A7C2_VIS_FLAG, 0, 0);
    }
}

static void a7c2_memset(void *dst, uint8_t v, uint32_t n) {
    uint8_t *p = (uint8_t *)dst;
    while (n--) *p++ = v;
}

static void a7c2_memcpy(void *dst, const void *src, uint32_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    while (n--) *d++ = *s++;
}

static uint32_t rd32(uint32_t addr, unsigned off) { return *(const volatile uint32_t *)(addr + off); }
static unsigned rd8(uint32_t addr, unsigned off) { return *(const volatile uint8_t *)(addr + off); }

static int32_t clamp_i32(int32_t v, int32_t lo, int32_t hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static int str_append(char *dst, int pos, int cap, const char *src) {
    while (*src && pos < cap - 1) dst[pos++] = *src++;
    dst[pos] = '\0';
    return pos;
}

static int uint_append(char *dst, int pos, int cap, uint32_t v, int pad2) {
    char tmp[12];
    int n = 0;
    if (v == 0u) {
        tmp[n++] = '0';
    } else {
        while (v > 0u && n < 11) {
            uint32_t q = 0u;
            while (v >= 10u) { v -= 10u; q++; }
            tmp[n++] = (char)('0' + v);
            v = q;
        }
    }
    if (pad2 && n == 1 && pos < cap - 1) dst[pos++] = '0';
    while (n > 0 && pos < cap - 1) dst[pos++] = tmp[--n];
    dst[pos] = '\0';
    return pos;
}

/* ---- v7：硬件按键拦截钩子（FW 2.00 版）----
 * 2.03 钩的是 libObj+0x0089ffd6（EventQueue::push）；2.00 在 libObj+0x008987ff
 * （绝对 0x065987fe，入口指令 90b583b000af04467960 与 2.03 逐字节相同，且正好在
 * EventManager::push 0x89a0bd 前 0x18bf，与 2.03 的 0x18be 偏移吻合）。
 * 钩子只在我们图层可见（或让出等恢复）时吃掉方向/OK/MENU 键交给 tick 处理。*/
static int a7c2_is_shutter_evt(uint32_t id) {
    return ((id & 0xfffffff0u) == 0x15010010u);
}
static int a7c2_is_shutter_rel(uint32_t id) {
    return a7c2_is_shutter_evt(id) && ((id & 0xfu) == 1u);
}

extern uint32_t a7c2_orig_evq_push(void *queue, void *ev);
uint32_t a7c2_evq_push_hook(void *queue, void *ev) {
    volatile struct a7c2_state *s = A7C2_STATE;
    if (s->magic == A7C2_MAGIC && ev && !s->pass_key) {
        uint32_t id = *(const volatile uint32_t *)((uintptr_t)ev + 4u);
        if (s->pass_id && id == s->pass_id) {
            if ((int32_t)(now_ms() - s->pass_until_ms) < 0) {
                return a7c2_orig_evq_push(queue, ev);
            }
            s->pass_id = 0u;
        }
        if (s->shutter_guard_until) {
            if ((int32_t)(now_ms() - s->shutter_guard_until) >= 0) {
                s->shutter_guard_until = 0u;
            } else if (a7c2_is_shutter_evt(id)) {
                /* v33：菜单已由 tick 关闭后，这一轮物理快门的后续事件（S2/松开）
                 * 继续吞掉，避免回到取景后误触发拍照或留下半按状态；松开即解除保护。*/
                if (a7c2_is_shutter_rel(id)) s->shutter_guard_until = 0u;
                return 0u;
            }
        }
        if (s->in_sub == 2 && !s->visible) {
            if (id == KEY_MENU_PRESS || id == KEY_ENTER_PRESS) s->sub_resume_ms = 1u;
            return a7c2_orig_evq_push(queue, ev);
        }
        if (s->visible) {
            a7c2_trace_ev(s, "KEY", id);
            if (id == KEY_DOWN_PRESS || id == KEY_WHEEL_CW) { s->pending_v++; return 0u; }
            if (id == KEY_UP_PRESS || id == KEY_WHEEL_CCW)  { s->pending_v--; return 0u; }
            if (id == KEY_RIGHT_PRESS)                      { s->pending_h++; return 0u; }
            if (id == KEY_LEFT_PRESS)                       { s->pending_h--; return 0u; }
            if (id == KEY_ENTER_PRESS)                      { s->pending_ok = 1u; return 0u; }
            if (id == KEY_MENU_PRESS)                       { s->pending_menu = 1u; return 0u; }
            if (id == KEY_UP_REL || id == KEY_DOWN_REL ||
                id == KEY_LEFT_REL || id == KEY_RIGHT_REL ||
                id == KEY_ENTER_REL || id == KEY_MENU_REL)  { return 0u; }
            /* v33：快门（S1 半按 / S2 全按）。按原厂菜单逻辑，菜单打开时按快门
             * 直接回到拍摄界面。这里不能在下面 0x15010000 功能键层里随手吞掉：
             * 快门事件（0x15010012/14/11）也落在该前缀内，之前被整段吞掉导致
             * 底层快门状态与 UI 失配，卡死并重启。改为本地挂起，由 tick 走已经
             * 验证稳定的“隐藏覆盖层 + 原生 MENU 关闭”路径干净退出。*/
            if (a7c2_is_shutter_evt(id)) {
                if (a7c2_is_shutter_rel(id)) {
                    if (s->pending_shutter_exit) s->shutter_rel_seen = 1u;
                    return 0u;
                }
                {
                    uint32_t t = now_ms();
                    if (!s->pending_shutter_exit) {
                        s->pending_shutter_exit = 1u;
                        s->shutter_rel_seen = 0u;
                        s->shutter_guard_until = t + 500u;
                        s->pending_play = 0u;
                        s->play_phase = 0u;
                    }
                    a7c2_trace_ev(s, "SHUTKEY", id);
                }
                return 0u;
            }
            /* v30：菜单打开时按 A7C 官方逻辑重建按键状态机。
             * 0x15010000..0x15010fff 是功能键层（Fn/Play/C1/C2/AF-ON/AEL/AF-MF/Delete/
             * 录像/自定义键等）；菜单打开时除下面显式处理的 Fn/Play 外，原生一律禁用，
             * 整段吞掉，避免任何未知自定义键把屏外的原生菜单对象/页面唤出来。*/
            if ((id & 0xfffff000u) == 0x15010000u) {
                if (id == KEY_FN_PRESS) {
                    uint32_t t = now_ms();
                    if (!s->fn_key_ms || (uint32_t)(t - s->fn_key_ms) >= 150u) {
                        s->fn_key_ms = t ? t : 1u;
                        s->pending_fn = 1u;
                    }
                    return 0u;
                }
                if (id == KEY_FN_REL) return 0u;
                if (id == KEY_PLAY_PRESS) { s->pending_play = 1u; s->pending_shutter_exit = 0u; s->shutter_rel_seen = 0u; return 0u; }
                if (id == KEY_PLAY_REL) return 0u;
                /* 其余功能键/自定义键（含镜头 Fn、AF-ON、AEL、C1/C2、删除、录像键等）菜单内禁用 */
                return 0u;
            }
            /* 0x15010xxx 之外的键（模式拨盘/快门/电源等）仍原样放行 */
            s->pass_id = id;
            s->pass_until_ms = now_ms() + 120u;
            s->pass_key = 1u;
            uint32_t passed = a7c2_orig_evq_push(queue, ev);
            s->pass_key = 0u;
            return passed;
        }
    }
    return a7c2_orig_evq_push(queue, ev);
}

/* Send single native key event with 120ms pass-through window so multi-hop EventQueue::push never swallows it! */
static void push_key_native(volatile struct a7c2_state *s, uint32_t event_id) {
    uint32_t mgr = rd32(FN_EVMGR_SLOT, 0u);
    if (!mgr || !event_id) return;
    s->pass_id = event_id;
    s->pass_until_ms = now_ms() + 120u;
    s->pass_key = 1u;
    void *ev = ((void *(*)(uint32_t))FN_OP_NEW)(16u);
    if (ev) {
        ((void (*)(void *, uint32_t, uint8_t, uint8_t))FN_EV_CTOR)(ev, event_id, 4u, 1u);
        ((void (*)(uint32_t, void *, uint32_t))FN_EVMGR_PUSH)(mgr, ev, 1u);
    }
    s->pass_key = 0u;
}

static void sync_refresh_rows(uint32_t menu) {
    ((void (*)(uint32_t))MT_MENU_BINDING)(menu);
    ((void (*)(uint32_t, uint32_t))MT_MENU_REFRESH)(menu, 0u);
    A7C2_STATE->need_rehide = 1u;
}

static void sync_refresh_full(uint32_t menu) {
    ((void (*)(uint32_t))MT_MENU_BINDING)(menu);
    ((void (*)(uint32_t))MT_MENU_REFRESH_TAB)(menu);
    ((void (*)(uint32_t, uint32_t))MT_MENU_REFRESH)(menu, 0u);
    A7C2_STATE->need_rehide = 1u;
}

static uint32_t find_setting_menu_view(uint32_t menu) {
    uint32_t vid = rd32(menu, 0x14cu);
    uint32_t vm = rd32(FN_VIEW_MGR_SLOT, 0u);
    if (!vm) return 0u;
    int cnt = (int)rd32(vm, 0u);
    uint32_t entries = rd32(vm, 0x20u);
    if (!entries || cnt <= 0 || cnt > 128) return 0u;
    for (int i = 0; i < cnt; i++) {
        uint32_t ent = entries + (uint32_t)i * 16u;
        uint32_t vwrap = rd32(ent, 4u);
        if (!vwrap || rd32(ent, 8u) != vid) continue;
        if (rd32(vwrap, 0u) == MT_VT_VIEW_SETTING) return vwrap;
        uint32_t inner = rd32(vwrap, 0x18u);
        if (inner && rd32(inner, 0u) == MT_VT_VIEW_SETTING) return inner;
    }
    return 0u;
}

static uint32_t lookup_live_menu(volatile struct a7c2_state *s) {
    uint32_t err = ~0u;
    uint32_t (*lookup)(uint32_t, uint32_t, uint32_t, uint32_t *) = (void *)FN_WGT_LOOKUP;
    uint32_t menu = lookup(0xaadca2c7u, 0xdfdc8dddu, 0xa056f604u, &err);
    if (err || !menu || rd32(menu, 0u) != MT_VT_MENU_TAB || rd32(menu, 0x1cu) != menu) return 0u;
    if (rd8(menu, 0x21u) != 2u) return 0u;
    if (!s || s->hidden_menu != menu) {
        int (*inh_mode)(uint32_t) = (void *)FN_WGT_INH_MODE;
        if (inh_mode(menu) > 2) return 0u;
    }
    return menu;
}

/* v26：原生 PAS_MenuListTab 是全局复用对象（主菜单、拍摄界面 Fn 菜单等会复用同一对象）。
 * 之前只在 lookup_live_menu() 恰好返回同一对象时才恢复坐标，菜单关闭/切 Fn 菜单时
 * lookup 返回 0，导致对象永久留在 x=-2000：屏幕上看不到或触摸热区错位。
 * 这里改为按对象头做有效性校验后直接恢复坐标，并在非覆盖层状态持续轮询复用场景。*/
static int a7c2_menu_obj_valid(uint32_t m) {
    if (!m) return 0;
    if (rd32(m, 0u) != MT_VT_MENU_TAB) return 0;
    if (rd32(m, 0x1cu) != m) return 0;
    return 1;
}

static void a7c2_restore_menu_pos(uint32_t m) {
    if (!a7c2_menu_obj_valid(m)) return;
    if (rd32(m, 0x4cu) != 0u) {
        const float home[2] = {0.0f, 0.0f};
        ((vec2_fn)FN_WIDGET_SET_POS)((void *)m, home);
    }
}

static void a7c2_hide_old_menu(volatile struct a7c2_state *s, uint32_t menu, int hide) {
    if (hide) {
        if (menu) {
            if (!a7c2_menu_obj_valid(menu)) {
                if (s->hidden_menu == menu) s->hidden_menu = 0u;
                return;
            }
            /* 对象变化时先把旧对象恢复到 0，避免旧对象残留 x=-2000 影响后续复用。*/
            if (s->hidden_menu && s->hidden_menu != menu)
                a7c2_restore_menu_pos(s->hidden_menu);
            /* 原生刷新/动画会重置根菜单 localPos，发现 reset 就重新压出屏幕；
             * v22 不再修改 Widget hitMargin（见上方说明）。*/
            if (s->hidden_menu != menu || rd32(menu, 0x4cu) != 0xC4FA0000u) {
                const float off[2] = {-2000.0f, 0.0f};
                ((vec2_fn)FN_WIDGET_SET_POS)((void *)menu, off);
                s->hidden_menu = menu;
                s->need_rehide = 0u;
            }
        }
    } else if (s->hidden_menu) {
        /* 显式让出给原生界面（经典菜单 / 屏幕校色 / 卸载）时立刻恢复。*/
        a7c2_restore_menu_pos(s->hidden_menu);
        s->hidden_menu = 0u;
        s->need_rehide = 0u;
    }
}

/* 每次重画后：确保旧菜单被压到屏外，并把自定义层重新提到最上层。
 * v19 底层加固：只在 need_rehide 或菜单对象变化时才做 SET_POS，避免滑杆拖动时反复触发布局。*/
static void a7c2_after_draw(volatile struct a7c2_state *s, uint32_t menu)
{
    int need_top = (s->need_rehide != 0u);
    if (menu) {
        if (s->hidden_menu != menu || rd32(menu, 0x4cu) != 0xC4FA0000u) need_top = 1;
        a7c2_hide_old_menu(s, menu, 1);   /* 内部自检实际坐标，正常时只是一次读内存 */
    }
    s->need_rehide = 0u;
    /* 只在切页/原生重置图层顺序时置顶，不在滑杆拖动每一帧都抢图层，避免周期性卡顿 */
    if (need_top && s->layer) ((unary_fn)FN_LAYER_MOVE_LAST)(s->layer);
}

static uint32_t detect_menu_mode(volatile struct a7c2_state *s, uint32_t *out_menu) {
    int (*fn_exists)(void) = (void *)MT_FN_EXISTS;
    if (fn_exists()) return 0u;
    uint32_t menu = lookup_live_menu(s);
    if (!menu) return 0u;
    if (out_menu) *out_menu = menu;
    int (*popup_open)(uint32_t) = (void *)MT_POPUP_OPEN;
    if (popup_open(menu + 0xfb20u)) return 2u;
    int (*main_state)(uint32_t) = (void *)MT_MENU_MAIN_STATE;
    if (main_state(menu)) return 1u;
    return 0u;
}



/* ---- Widget helpers（v31：带脏检查，值没变就不发跨库 FFI 调用）---- */
static uint32_t f32_bits(float f) {
    union { float fv; uint32_t uv; } u;
    u.fv = f;
    return u.uv;
}
static uint32_t pack_i16_pair(int a, int b) {
    return (uint32_t)(uint16_t)(int16_t)a | ((uint32_t)(uint16_t)(int16_t)b << 16);
}
static int panel_index(volatile struct a7c2_state *s, const void *w) {
    uint32_t off = (uint32_t)(uintptr_t)w - (uint32_t)(uintptr_t)&s->panels[0][0];
    if (off < (uint32_t)(A7C2_NUM_PANELS * A7C2_PANEL_BYTES) && (off & (A7C2_PANEL_BYTES - 1u)) == 0u)
        return (int)(off >> 9);
    return -1;
}
static int label_index(volatile struct a7c2_state *s, const void *w) {
    uint32_t off = (uint32_t)(uintptr_t)w - (uint32_t)(uintptr_t)&s->labels[0][0];
    if (off < (uint32_t)(A7C2_NUM_LABELS * A7C2_LABEL_BYTES) && (off & (A7C2_LABEL_BYTES - 1u)) == 0u)
        return (int)(off >> 10);
    return -1;
}
static uint32_t label_text_tag(const char *t) {
    uint32_t h = 2166136261u;
    if (!t) t = "";
    while (*t) { h ^= (uint8_t)*t++; h *= 16777619u; }
    h = (h & 0x3fffffffu) | 0x80000000u;
    return h ? h : 0x80000001u;
}
static uint32_t label_rid_tag(uint32_t rid) {
    return 0x40000000u | (rid & 0x3fffffffu);
}
/* 文本/资源 ID 缓存：同一标签内容没变时跳过 GEN_Label 的重排/重建纹理。*/
static void label_set_text(volatile struct a7c2_state *s, void *w, const char *text) {
    int li = label_index(s, w);
    uint32_t tag = label_text_tag(text);
    if (li >= 0) {
        if (s->lbl_txt_sig[li] == tag) return;
        s->lbl_txt_sig[li] = tag;
    }
    ((text_fn)FN_LABEL_SET_TEXT)(w, text);
}
static void place_panel(volatile struct a7c2_state *s, void *w, int x, int y, int width, int height) {
    int idx = panel_index(s, w);
    if (idx >= 0) {
        uint32_t xy = pack_i16_pair(x, y);
        uint32_t wh = pack_i16_pair(width, height);
        if (s->pnl_xy[idx] != xy) {
            const float p[2] = {(float)x, (float)y};
            ((vec2_fn)FN_WIDGET_SET_POS)(w, p);
            s->pnl_xy[idx] = xy;
        }
        if (s->pnl_wh[idx] != wh) {
            ((size_fn)FN_PANEL_SET_SIZE)(w, (float)width, (float)height);
            s->pnl_wh[idx] = wh;
        }
        return;
    }
    const float xy[2] = {(float)x, (float)y};
    ((vec2_fn)FN_WIDGET_SET_POS)(w, xy);
    ((size_fn)FN_PANEL_SET_SIZE)(w, (float)width, (float)height);
}

static void style_panel(volatile struct a7c2_state *s, void *w, const unsigned char *fill,
                        const unsigned char *edge, float ew) {
    int idx = panel_index(s, w);
    if (idx >= 0) {
        uint32_t fv = (uint32_t)(uintptr_t)fill;
        if (s->pnl_fill[idx] != fv) {
            ((color_fn)FN_PANEL_SET_COLOR)(w, fill);
            s->pnl_fill[idx] = fv;
        }
        uint32_t eb = f32_bits(ew);
        if (s->pnl_ew[idx] != eb) {
            ((size_fn)FN_PANEL_SET_ESIZE)(w, ew, ew);
            s->pnl_ew[idx] = eb;
        }
        if (edge) {
            uint32_t ev = (uint32_t)(uintptr_t)edge;
            if (s->pnl_edge[idx] != ev) {
                ((color_fn)FN_PANEL_SET_ECOLOR)(w, edge);
                s->pnl_edge[idx] = ev;
            }
        }
        return;
    }
    ((color_fn)FN_PANEL_SET_COLOR)(w, fill);
    ((size_fn)FN_PANEL_SET_ESIZE)(w, ew, ew);
    if (edge) ((color_fn)FN_PANEL_SET_ECOLOR)(w, edge);
}

static void place_label_scaled(volatile struct a7c2_state *s, void *w, int x, int y, int width, int height,
                               float scale, float inv_scale, const unsigned char *tint) {
    int idx = label_index(s, w);
    if (idx >= 0) {
        uint32_t xy = pack_i16_pair(x, y);
        if (s->lbl_xy[idx] != xy) {
            const float p[2] = {(float)x, (float)y};
            ((vec2_fn)FN_WIDGET_SET_POS)(w, p);
            s->lbl_xy[idx] = xy;
        }
        float fw = (float)width * inv_scale;
        float fh = (float)height * inv_scale;
        uint32_t wb = f32_bits(fw), hb = f32_bits(fh);
        if (s->lbl_szw[idx] != wb || s->lbl_szh[idx] != hb) {
            ((size_fn)FN_LABEL_SET_SIZE)(w, fw, fh);
            s->lbl_szw[idx] = wb;
            s->lbl_szh[idx] = hb;
        }
        uint32_t sb = f32_bits(scale);
        if (s->lbl_scale[idx] != sb) {
            const float sc[2] = {scale, scale};
            ((vec2_fn)FN_WIDGET_SET_SCALE)(w, sc);
            s->lbl_scale[idx] = sb;
        }
        if (tint) {
            uint32_t tv = (uint32_t)(uintptr_t)tint;
            if (s->lbl_tint[idx] != tv) {
                ((color_fn)FN_WIDGET_SET_COLOR)(w, tint);
                s->lbl_tint[idx] = tv;
            }
        }
        return;
    }
    const float xy[2] = {(float)x, (float)y};
    const float sc[2] = {scale, scale};
    ((vec2_fn)FN_WIDGET_SET_POS)(w, xy);
    ((size_fn)FN_LABEL_SET_SIZE)(w, (float)width * inv_scale, (float)height * inv_scale);
    ((vec2_fn)FN_WIDGET_SET_SCALE)(w, sc);
    if (tint) ((color_fn)FN_WIDGET_SET_COLOR)(w, tint);
}

static void init_panel(void *buf, uint32_t layer_id) {
    a7c2_memset(buf, 0, A7C2_PANEL_BYTES);
    ((ctor_fn)FN_PANEL_CTOR)(buf);
    ((layer_id_fn)FN_WIDGET_SET_LAYER)(buf, &layer_id);
}

static void init_label(void *buf, uint32_t layer_id, uint32_t halign) {
    a7c2_memset(buf, 0, A7C2_LABEL_BYTES);
    ((ctor_fn)FN_LABEL_CTOR)(buf);
    uint32_t attrs[6] = {
        FONT_SONY_CJK, 0x0207a00fu, 0x0207a000u, halign, 0x02076002u, 0xffffffffu
    };
    a7c2_memcpy((uint8_t *)buf + 0x2b4u, attrs, sizeof(attrs));
    ((u32_fn)FN_LABEL_SET_FONT)(buf, FONT_SONY_CJK);
    if (!*(void *const *)((const uint8_t *)buf + 0x1f4u)) {
        attrs[0] = FONT_SONY_ENG;
        a7c2_memcpy((uint8_t *)buf + 0x2b4u, attrs, sizeof(attrs));
        ((u32_fn)FN_LABEL_SET_FONT)(buf, FONT_SONY_ENG);
    }
    ((u32_fn)FN_LABEL_SET_HALIGN)(buf, halign);
    ((u32_fn)FN_LABEL_SET_VALIGN)(buf, 0x02066029u);
    ((layer_id_fn)FN_WIDGET_SET_LAYER)(buf, &layer_id);
}

/* 行号常量（2026-12-15：运行时 getText 识别会崩，已撤回；行序变化时改这里） */
static uint32_t find_sc_row(uint32_t menu, uint32_t rows)
{
    (void)menu; (void)rows;
    return A7C2_SC_ROW;
}

/* v29: 原厂很多行值不是单一 resid，而是 VariantInfoArray（同一 resid 按机型/模式选择文本，
 * 如 24M/32M、4K24/4K60）。只 copy resid 会显示资源表默认变体（A7C II 的 32M、4K60）。
 * 这里同时复制源标签的 VariantInfoArray；按内容签名去重，避免每帧深拷贝造成堆抖动。 */
/* v30: 只对语义字段做签名（类型/resid/数值），不把 vp 指针和 libra::String 的
 * 堆指针算进去；否则原生每次刷新队列重建，签名每帧都变，会触发每帧深拷贝把渲染拖死。 */
static uint32_t label_variant_sig(uint32_t vp)
{
    uint32_t h = 2166136261u;
    uint32_t begin, end, n, i;
    begin = rd32(vp, 4u);
    end = rd32(vp, 8u);
    if (begin && end >= begin) {
        n = (end - begin) / 36u;
        if (n > 64u) n = 64u;
        h = (h ^ n) * 16777619u;
        for (i = 0; i < n; i++) {
            uint32_t e = begin + i * 36u;
            h = (h ^ rd32(e, 0u)) * 16777619u;
            h = (h ^ rd32(e, 4u)) * 16777619u;
            h = (h ^ rd32(e, 32u)) * 16777619u;
        }
    }
    return h ? h : 1u;
}

/* v30/v31: 只有值标签 (LBL_ROW_VAL0..+6) 才需要 variant；名字标签直接用 rid。
 * v31：加文本/资源 ID 缓存——rid 没变就不调 setText、不重建标签纹理；
 * variant 签名只在 rid 变化或 150ms 到期时检查，不再每帧扫 VariantInfoArray。*/
static void set_label_from_src(volatile struct a7c2_state *s, uint32_t li, void *dst_lbl, void *src_lbl) {
    uint32_t rid = ((get_u32_fn)FN_LABEL_GET_RESID)(src_lbl);
    int is_val = (li >= LBL_ROW_VAL0 && li < LBL_ROW_VAL0 + A7C2_SET_ROWS);
    if (rid != 0xffffffffu && rid != 0u) {
        uint32_t tag = label_rid_tag(rid);
        int rid_changed = (s->lbl_txt_sig[li] != tag);
        uint32_t vp = is_val ? rd32((uint32_t)src_lbl, 0x2d8u) : 0u;
        if (rid_changed) {
            ((u32_fn)FN_LABEL_SET_RESID)(dst_lbl, rid);
            s->lbl_txt_sig[li] = tag;
            s->lbl_var_sig[li] = 0u;
        }
        if (is_val && vp && (vp & 3u) == 0u) {
            uint32_t dvp = rd32((uint32_t)dst_lbl, 0x2d8u);
            uint32_t t = s->frame_now_ms ? s->frame_now_ms : now_ms();
            if (rid_changed || !dvp || !s->last_var_ms || (uint32_t)(t - s->last_var_ms) >= 150u) {
                uint32_t sig = label_variant_sig(vp);
                if (rid_changed || !dvp || s->lbl_var_sig[li] != sig) {
                    ((variant_fn)FN_LABEL_SET_VARIANT)(dst_lbl, (const void *)vp);
                    s->lbl_var_sig[li] = sig;
                    s->last_var_ms = t ? t : 1u;
                }
            }
        } else if (is_val) {
            s->lbl_var_sig[li] = 0u;
        }
    } else {
        label_set_text(s, dst_lbl, "");
        if (is_val) s->lbl_var_sig[li] = 0u;
    }
}

static void set_label_rid(volatile struct a7c2_state *s, void *dst_lbl, uint32_t rid) {
    if (rid != 0xffffffffu && rid != 0u) {
        int li = label_index(s, dst_lbl);
        uint32_t tag = label_rid_tag(rid);
        if (li >= 0) {
            if (s->lbl_txt_sig[li] == tag) return;
            s->lbl_txt_sig[li] = tag;
        }
        ((u32_fn)FN_LABEL_SET_RESID)(dst_lbl, rid);
    } else {
        label_set_text(s, dst_lbl, "");
    }
}

/* Crisp 6-primitive Sony A7 IV / A7C II white vector icons inside each colored square block (x=8..58, y..y+52) */
static void draw_rail_icon(volatile struct a7c2_state *s, uint32_t slot, int y, const unsigned char *bg) {
    void *p[A7C2_ICON_PRIMS];
    for (uint32_t k = 0; k < A7C2_ICON_PRIMS; k++) {
        p[k] = (void *)s->panels[PNL_ICON0 + slot * A7C2_ICON_PRIMS + k];
        place_panel(s, p[k], -100, 0, 1, 1);
    }
    int cx = 48, cy = y + 26;
    if (slot == 0u) {
        /* My Menu: Crisp 5-point Star silhouette */
        place_panel(s, p[0], cx - 2,  cy - 12, 4,  8);   style_panel(s, p[0], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[1], cx - 12, cy - 4,  24, 4);   style_panel(s, p[1], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[2], cx - 7,  cy,      14, 5);   style_panel(s, p[2], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[3], cx - 9,  cy + 4,  6,  7);   style_panel(s, p[3], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[4], cx + 3,  cy + 4,  6,  7);   style_panel(s, p[4], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[5], cx - 3,  cy - 2,  6,  4);   style_panel(s, p[5], bg, C_TRANSPARENT, 0.0f);
    } else if (slot == 1u) {
        /* Shooting: Sony Camera Outline + Viewfinder + Lens Ring + Movie Corner Badge (Photo 2!) */
        place_panel(s, p[0], cx - 14, cy - 8,  26, 17);  style_panel(s, p[0], bg, C_WHITE, 2.0f);
        place_panel(s, p[1], cx - 6,  cy - 12, 10, 5);   style_panel(s, p[1], bg, C_WHITE, 2.0f);
        place_panel(s, p[2], cx - 6,  cy - 4,  10, 10);  style_panel(s, p[2], bg, C_WHITE, 2.0f);
        place_panel(s, p[3], cx + 5,  cy + 3,  10, 9);   style_panel(s, p[3], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[4], cx + 7,  cy + 5,  6,  5);   style_panel(s, p[4], bg, C_TRANSPARENT, 0.0f);
    } else if (slot == 2u) {
        /* Exposure / Movie: Sony +/- Box (Photo 2!) */
        place_panel(s, p[0], cx - 13, cy - 10, 26, 20);  style_panel(s, p[0], bg, C_WHITE, 2.0f);
        place_panel(s, p[1], cx - 10, cy - 5,  8,  2);   style_panel(s, p[1], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[2], cx - 7,  cy - 8,  2,  8);   style_panel(s, p[2], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[3], cx + 2,  cy + 3,  8,  2);   style_panel(s, p[3], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[4], cx - 2,  cy - 5,  2,  10);  style_panel(s, p[4], C_WHITE, C_TRANSPARENT, 0.0f);
    } else if (slot == 3u) {
        /* Playback: Crisp 16:9 Frame + Tapered Right-Pointing Play Triangle (Photo 2!) */
        place_panel(s, p[0], cx - 14, cy - 10, 28, 20);  style_panel(s, p[0], bg, C_WHITE, 2.0f);
        place_panel(s, p[1], cx - 5,  cy - 6,  3,  12);  style_panel(s, p[1], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[2], cx - 2,  cy - 4,  3,  8);   style_panel(s, p[2], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[3], cx + 1,  cy - 2,  3,  4);   style_panel(s, p[3], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[4], cx + 4,  cy - 1,  2,  2);   style_panel(s, p[4], C_WHITE, C_TRANSPARENT, 0.0f);
    } else if (slot == 4u) {
        /* Network: Crisp Sony Globe with Equator + Meridian + Parallels (Photo 2!) */
        place_panel(s, p[0], cx - 11, cy - 11, 22, 22);  style_panel(s, p[0], bg, C_WHITE, 2.0f);
        place_panel(s, p[1], cx - 5,  cy - 11, 10, 22);  style_panel(s, p[1], bg, C_WHITE, 2.0f);
        place_panel(s, p[2], cx - 11, cy - 1,  22, 2);   style_panel(s, p[2], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[3], cx - 11, cy - 6,  22, 2);   style_panel(s, p[3], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[4], cx - 11, cy + 4,  22, 2);   style_panel(s, p[4], C_WHITE, C_TRANSPARENT, 0.0f);
    } else if (slot == 5u) {
        /* Setup: Crisp Sony Toolbox Briefcase with Handle + Lid Seam + Center Clasp (Photo 2!) */
        place_panel(s, p[0], cx - 14, cy - 6,  28, 17);  style_panel(s, p[0], bg, C_WHITE, 2.0f);
        place_panel(s, p[1], cx - 6,  cy - 11, 12, 6);   style_panel(s, p[1], bg, C_WHITE, 2.0f);
        place_panel(s, p[2], cx - 14, cy,      28, 2);   style_panel(s, p[2], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[3], cx - 3,  cy - 2,  6,  6);   style_panel(s, p[3], C_WHITE, C_TRANSPARENT, 0.0f);
    } else {
        /* Mods: Crisp 2x2 Plugin Grid */
        place_panel(s, p[0], cx - 10, cy - 10, 9,  9);   style_panel(s, p[0], C_WHITE, C_TRANSPARENT, 0.0f);
        place_panel(s, p[1], cx + 1,  cy - 10, 9,  9);   style_panel(s, p[1], bg, C_WHITE, 2.0f);
        place_panel(s, p[2], cx - 10, cy + 1,  9,  9);   style_panel(s, p[2], bg, C_WHITE, 2.0f);
        place_panel(s, p[3], cx + 1,  cy + 1,  9,  9);   style_panel(s, p[3], C_WHITE, C_TRANSPARENT, 0.0f);
    }
}

static void a7c2_sync_page_scroll(volatile struct a7c2_state *s, uint32_t page_sel, uint32_t pages) {
    int32_t p0 = (int32_t)page_sel - 1;
    int32_t max_top = ((int32_t)pages > A7C2_PAGE_ROWS) ? ((int32_t)pages - A7C2_PAGE_ROWS) : 0;
    if (p0 < s->page_scroll) s->page_scroll = p0;
    if (p0 >= s->page_scroll + A7C2_PAGE_ROWS) s->page_scroll = p0 - A7C2_PAGE_ROWS + 1;
    s->page_scroll = clamp_i32(s->page_scroll, 0, max_top);
}

/* ---- 小工具：无 libc，自己转数字 ---- */
static int u_utoa(char *d, uint32_t v)
{
    /* 不用除法：-nostdlib 里 % / 会把 __aeabi_uidivmod 引进来，链接必挂 */
    static const uint32_t P[10] = { 1000000000u, 100000000u, 10000000u, 1000000u,
                                    100000u, 10000u, 1000u, 100u, 10u, 1u };
    int n = 0, i, started = 0;
    for (i = 0; i < 10; i++) {
        uint32_t c = 0;
        while (v >= P[i]) { v -= P[i]; c++; }
        if (c || started || i == 9) { d[n++] = (char)('0' + (int)c); started = 1; }
    }
    d[n] = 0;
    return n;
}
static void u_ms(char *d, uint32_t ms)
{
    uint32_t sec = 0, tenth = 0;
    int n;
    while (ms >= 1000u) { ms -= 1000u; sec++; }
    while (ms >= 100u)  { ms -= 100u; tenth++; }
    n = u_utoa(d, sec);
    d[n++] = '.';
    d[n++] = (char)('0' + (int)tenth);
    d[n++] = 's';
    d[n] = 0;
}
static void u_sec(char *d, uint32_t ms)
{
    uint32_t sec = 0;
    int n;
    while (ms >= 1000u) { ms -= 1000u; sec++; }
    n = u_utoa(d, sec);
    d[n++] = 's';
    d[n] = 0;
}


/* ================= 超采（4K 150M / 1080 10bit 4:2:2） =================
 * 直接从我们原来的 hires.c / hireshd.c 搬过来的补丁字节与位点；
 * 走 /dev/mem 读写，不需要第三方 mod。*/
static const unsigned char HR_W100[20] = { 0x68,0x20,0x17,0x00,0x07,0x00,0x00,0x00,0xAE,0x2F,0x00,0x00,0x05,0x00,0x00,0x00,0x74,0x19,0x03,0x00 };
static const unsigned char HR_W150[20] = { 0x9C,0xB0,0x22,0x00,0x07,0x00,0x00,0x00,0x85,0x47,0x00,0x00,0x05,0x00,0x00,0x00,0x2E,0xA6,0x04,0x00 };
static const unsigned char HR_S_AIC1[6] = { 0x04,0x22,0x12,0x92,0x03,0x32 };
static const unsigned char HR_P_AIC1[6] = { 0x06,0x22,0x12,0x92,0x01,0x32 };
static const unsigned char HR_S_AIC2[6] = { 0x04,0x22,0x24,0x92,0x03,0x32 };
static const unsigned char HR_P_AIC2[6] = { 0x06,0x22,0x24,0x92,0x01,0x32 };
static const unsigned char HR_S_APL0[8] = { 0x01,0x3B,0x04,0x2B,0x1A,0xD8,0xE5,0x4B };
static const unsigned char HR_P_APL0[8] = { 0x00,0x2B,0x1B,0xD0,0x01,0x23,0x17,0xE0 };
static const unsigned char HR_S_IMOLA[26] = { 0x84,0xF8,0x20,0x60,0x84,0xF8,0x21,0x60,0xE3,0x61,0x02,0x23,0x84,0xF8,0x22,0x60,0x84,0xF8,0x23,0x30,0xD5,0xF8,0xB0,0x77,0x00,0x2F };
static const unsigned char HR_P_IMOLA[26] = { 0x26,0x62,0xD5,0xF8,0xB0,0x77,0x00,0x2F,0x08,0xBF,0x5B,0x00,0xE3,0x61,0x02,0x23,0x84,0xF8,0x23,0x30,0x00,0x2F,0x00,0xBF,0x00,0xBF };
static const unsigned char HR_S_MP4[42] = { 0xB9,0xF8,0x04,0x30,0xA0,0xF8,0xEA,0x36,0x07,0xF0,0x08,0xF9,0xB9,0xF8,0x08,0x90,0xA0,0xF8,0xEC,0x96,0x07,0xF0,0x02,0xF9,0x00,0x23,0x80,0xF8,0xE8,0x36,0x07,0xF0,0xFD,0xF8,0xB0,0xF8,0xEA,0x86,0x07,0xF0,0xF9,0xF8 };
static const unsigned char HR_P_MP4[42] = { 0xB9,0xF8,0x04,0x30,0xB9,0xF8,0x08,0x90,0xB3,0xF5,0x70,0x6F,0x04,0xBF,0x40,0xF2,0x80,0x73,0x40,0xF2,0x38,0x49,0xA0,0xF8,0xEA,0x36,0xA0,0xF8,0xEC,0x96,0x98,0x46,0x00,0x23,0x80,0xF8,0xE8,0x36,0x00,0xBF,0x00,0xBF };
static const unsigned char HR_S_PROF[6] = { 0x64,0x33,0x01,0x00,0x05,0x07 };
static const unsigned char HR_P_PROF[6] = { 0x7A,0x33,0x02,0x01,0x04,0x06 };

/* v6（2026-12-17）：v4 把 2.03 位点整体 −0x6F0 是错的——除 RATE/PROF 外的位点并不在同一平移上。
 * 以下地址改为在 2.00 av-cam.bin 里按 2.03 的原始字节序列逐条精确命中：
 *   AIC1  042212920332 唯一命中 0x0397180A
 *   AIC2  042224920332 唯一命中 0x03971924
 *   APL0  013b042b1ad8e54b 唯一命中 0x0393BEAA
 *   IMOLA 26 字节唯一命中 0x03A10F90
 *   RATE / PROF 在码率行表里（0x03EA52F0 / 0x03EA52DD）
 * MP4 clamp 位点在 2.00 上代码已改（2.03 的 42 字节序列找不到），v6 起不再写它。*/
#define HR_PA_AIC1    0x0397180Au
#define HR_PA_AIC2    0x03971924u
#define HR_PA_APL0    0x0393BEAAu
#define HR_PA_IMOLA   0x03A10F90u
#define HR_PA_PROF    0x03EA52DDu
#define HR_PA_RATE    0x03EA52F0u

static int hr_rd_fd(long f, uint32_t pa, unsigned char *buf, uint32_t n)
{
    uint32_t done = 0;
    if (f < 0) return -1;
    if (sc3(19, f, (long)pa, 0) < 0) return -2;
    while (done < n) {
        long r = sc3(3, f, (long)(buf + done), (long)(n - done));
        if (r <= 0) return -3;
        done += (uint32_t)r;
    }
    return 0;
}
static int hr_wr_fd(long f, uint32_t pa, const unsigned char *buf, uint32_t n)
{
    uint32_t done = 0;
    if (f < 0) return -1;
    if (sc3(19, f, (long)pa, 0) < 0) return -2;
    while (done < n) {
        long r = sc3(4, f, (long)(buf + done), (long)(n - done));
        if (r <= 0) return -3;
        done += (uint32_t)r;
    }
    return 0;
}
static int hr_rd(uint32_t pa, unsigned char *buf, uint32_t n)
{
    long f = sc3(5, (long)"/dev/mem", 0, 0);
    int rc;
    if (f < 0) return -1;
    rc = hr_rd_fd(f, pa, buf, n);
    sc3(6, f, 0, 0);
    return rc;
}
static int hr_wr(uint32_t pa, const unsigned char *buf, uint32_t n)
{
    long f = sc3(5, (long)"/dev/mem", 1, 0);
    int rc;
    if (f < 0) return -1;
    rc = hr_wr_fd(f, pa, buf, n);
    sc3(6, f, 0, 0);
    return rc;
}
static int hr_eq(const unsigned char *a, const unsigned char *b, uint32_t n)
{
    uint32_t i; for (i = 0; i < n; i++) if (a[i] != b[i]) return 0; return 1;
}
static int hr_state_4k(void)
{
    unsigned char b[20];
    if (hr_rd(HR_PA_RATE, b, 20) != 0) return -1;
    if (hr_eq(b, HR_W150, 20)) return 1;
    if (hr_eq(b, HR_W100, 20)) return 0;
    return -1;
}
static int hr_state_hd(void)
{
    unsigned char b[6];
    if (hr_rd(HR_PA_PROF, b, 6) != 0) return -1;
    if (hr_eq(b, HR_P_PROF, 6)) return 1;
    if (hr_eq(b, HR_S_PROF, 6)) return 0;
    return -1;
}
/* 预检：仅当该位点当前是“原样”或“补丁样”才写，否则跳过（防写错地址） */
static int hr_safe(uint32_t pa, const unsigned char *s, const unsigned char *p, uint32_t n)
{
    unsigned char c[26];
    if (n > sizeof(c)) return 0;
    if (hr_rd(pa, c, n) != 0) return 0;
    return hr_eq(c, s, n) || hr_eq(c, p, n);
}
static void hr_apply_4k(int on)
{
    /* 4K 码率档：只动码率行表（W100 <-> W150），其余位点保持原样 */
    if (hr_safe(HR_PA_RATE, HR_W100, HR_W150, 20))
        (void)hr_wr(HR_PA_RATE, on ? HR_W150 : HR_W100, 20);
}
static void hr_apply_hd(int on)
{
    /* 1080p 10-bit 4:2:2：AIC/APL0/IMOLA/PROF 四处（2.00 精确命中地址） */
    if (hr_safe(HR_PA_AIC1, HR_S_AIC1, HR_P_AIC1, 6))
        (void)hr_wr(HR_PA_AIC1, on ? HR_P_AIC1 : HR_S_AIC1, 6);
    if (hr_safe(HR_PA_AIC2, HR_S_AIC2, HR_P_AIC2, 6))
        (void)hr_wr(HR_PA_AIC2, on ? HR_P_AIC2 : HR_S_AIC2, 6);
    if (hr_safe(HR_PA_APL0, HR_S_APL0, HR_P_APL0, 8))
        (void)hr_wr(HR_PA_APL0, on ? HR_P_APL0 : HR_S_APL0, 8);
    if (hr_safe(HR_PA_IMOLA, HR_S_IMOLA, HR_P_IMOLA, 26))
        (void)hr_wr(HR_PA_IMOLA, on ? HR_P_IMOLA : HR_S_IMOLA, 26);
    if (hr_safe(HR_PA_PROF, HR_S_PROF, HR_P_PROF, 6))
        (void)hr_wr(HR_PA_PROF, on ? HR_P_PROF : HR_S_PROF, 6);
}

/* ================= v8：语言菜单解锁 =================
 * CmnViewSettingNodeSetupLanguage::_getSubNode @ CautionConfig+0xCBD155（VA 0x17CBD155）：
 *   Bkup_Read(0x1070316, &area) → area-0x3A：
 *     >28 / 不在掩码 → 用 cmnViewSettingNodesSetupLanguageDefault（34 项，全语言）
 *     掩码 0x104FF2F9 → Type1(33)；bit26(T) → TypeYF；bit11(E) → Type2(15)
 * 把 0xCBD174 处 `ldrb r3,[r7,#7]`(79 FB) 改成 `movs r3,#0x1F`(1F 23)，
 * 则 area-0x3A 为负数 → uxtb 后 >28 → 恒走 Default 全语言分支。*/
#define LANG_PATCH_PA 0x17CBD174u
static const unsigned char LANG_ORIG[2]  = { 0x79, 0xFB };
static const unsigned char LANG_PATCH[2] = { 0x1F, 0x23 };
static void lang_apply(int on)
{
    unsigned char b[2];
    if (hr_rd(LANG_PATCH_PA, b, 2) != 0) return;
    if (on) {
        if (b[0] == LANG_ORIG[0] && b[1] == LANG_ORIG[1])
            (void)hr_wr(LANG_PATCH_PA, LANG_PATCH, 2);
    } else {
        if (b[0] == LANG_PATCH[0] && b[1] == LANG_PATCH[1])
            (void)hr_wr(LANG_PATCH_PA, LANG_ORIG, 2);
    }
}

/* ================= v9：录像时长上限（libmprctrl 补丁）=================
 * MprCtrl::GetRecLimitTime @ libmprctrl +0x1531C：把 EEP 0x3C03A5 的字节（分钟）
 * 转成 时/分 写入 RecLimitTimeInfo。0x15370 处 ldrb r0,[r7,#7]（F8 79）
 * 改成 movs r0,#0xFF（FF 20）→ 恒返回 255 分钟 = 4h15m，不再受原 30 分钟限制。
 * 运行时从 /proc/self/maps 找 libmprctrl.so 基址（第一个映射的起始地址即加载基址），
 * 校验原字节后 mprotect(RWX) 就地改 2 字节 + cacheflush 0x0F0002；
 * mprotect 失败才退回 /dev/mem（且必须先读到原字节才写，防写错 PA）。*/
static int rl_has(const char *s, const char *sub)
{
    uint32_t i, j;
    for (i = 0; s[i]; i++) {
        for (j = 0; sub[j] && s[i + j] == sub[j]; j++) { }
        if (!sub[j]) return 1;
    }
    return 0;
}
static uint32_t rl_line_base(const char *s)
{
    uint32_t k = 0, v = 0;
    char c;
    while ((c = s[k]) != 0 && c != '-') {
        uint32_t d;
        if (c >= '0' && c <= '9') d = (uint32_t)(c - '0');
        else if (c >= 'a' && c <= 'f') d = (uint32_t)(c - 'a' + 10);
        else break;
        v = (v << 4) | d;
        k++;
    }
    return v;
}
static uint32_t find_lib_base(const char *sub)
{
    char buf[512];
    char line[256];
    uint32_t ln = 0;
    long fd = sc3(5, (long)"/proc/self/maps", 0, 0);
    if (fd < 0) return 0u;
    for (;;) {
        long r = sc3(3, fd, (long)buf, (long)sizeof(buf));
        long i;
        if (r <= 0) break;
        for (i = 0; i < r; i++) {
            char c = buf[i];
            if (c == '\n') {
                line[ln] = 0;
                if (rl_has(line, sub)) { sc3(6, fd, 0, 0); return rl_line_base(line); }
                ln = 0;
            } else if (ln < (uint32_t)sizeof(line) - 1u) {
                line[ln++] = c;
            }
        }
    }
    sc3(6, fd, 0, 0);
    return 0u;
}
static void rec_limit_apply(int on)
{
    uint32_t base = find_lib_base("mprctrl");
    uint32_t va;
    unsigned char *p;
    if (!base) return;
    va = base + 0x0015370u;
    p = (unsigned char *)va;
    if (!((p[0] == 0xF8u && p[1] == 0x79u) || (p[0] == 0xFFu && p[1] == 0x20u))) return;
    if (on && p[0] == 0xFFu) return;
    if (!on && p[0] == 0xF8u) return;
    if (sc3(125, (long)(va & ~0x0FFFu), 4096, 7) == 0) {
        p[0] = on ? 0xFFu : 0xF8u;
        p[1] = on ? 0x20u : 0x79u;
        sc3(0x0F0002, (long)(va & ~0x0FFFu), (long)(va & ~0x0FFFu) + 4096, 0);
    } else {
        unsigned char chk[2];
        if (hr_rd(va, chk, 2) == 0 && chk[0] == p[0] && chk[1] == p[1]) {
            static const unsigned char nb_on[2]  = { 0xFF, 0x20 };
            static const unsigned char nb_off[2] = { 0xF8, 0x79 };
            (void)hr_wr(va, on ? nb_on : nb_off, 2);
        }
    }
}

/* ================= v11：Cine422 完整模式（0/1/2 + 码率档 + GOP）=================
 * 上游 bionz-x-research mods/cine422 的 2.00 移植：行/通道表 = 2.03 整体 −0x6F0，已逐字段核对 av-cam.bin。
 *   row base 0x03EA52B8（stride 0x64）、create_ch 4K 0x03EA9C58 / HD 0x03EA9DE8（stride 0x28）
 * 模式（写在 4K 行 0 的 prof 6 字节里，可回读）：
 *   mode 0 = 4K 10b 4:2:0（可用码率档 100/150/200/240M、GOP 可选）
 *   mode 1 = 4K 10b 4:2:2 All-Intra（100M 固定、GOP 不生效）
 *   mode 2 = 4K 8b 4:2:2（100M 固定、GOP 不生效）
 *   off    = 原厂（4K 行 0..5 全部恢复原厂值）
 * 打开时 HD 行 10..14 一并升 1080p 10bit 4:2:2 @100M（对应上游 want_hd_10b）。
 * 未做：6K-1080 的代码位点（2.00 只对到 apl0/imola + 2 组 yc）、Debayer 50%、Movie NR。*/
#define CINE_ROW_BASE   0x03EA52B8u
#define CINE_ROW_STRIDE 0x64u
#define CINE_CH4K_BASE  0x03EA9C58u
#define CINE_CHHD_BASE  0x03EA9DE8u
#define CINE_CH_STRIDE  0x28u
static const unsigned char CINE_PROF_STK[6]   = { 0x64,0x33,0x01,0x00,0x05,0x07 };
static const unsigned char CINE_PROF_422I[6]  = { 0x7A,0x33,0x02,0x01,0x06,0x06 };
static const unsigned char CINE_PROF_420[6]   = { 0x6E,0x33,0x01,0x01,0x04,0x06 };
static const unsigned char CINE_PROF_822[6]   = { 0x7A,0x33,0x02,0x00,0x05,0x07 };
static const unsigned char CINE_CH_STK[6]     = { 0x00,0x01,0x01,0x03,0x05,0x07 };
static const unsigned char CINE_CH_422I[6]    = { 0x01,0x02,0x01,0x00,0x06,0x06 };
static const unsigned char CINE_CH_420[6]     = { 0x01,0x01,0x01,0x01,0x04,0x06 };
static const unsigned char CINE_CH_822[6]     = { 0x00,0x02,0x01,0x01,0x05,0x07 };
static const unsigned char CINE_HD42_STK[6]   = { 0x64,0x2A,0x01,0x00,0x05,0x07 };
static const unsigned char CINE_HD41_STK[6]   = { 0x64,0x29,0x01,0x00,0x05,0x07 };
static const unsigned char CINE_HD422_STK[6]  = { 0x7A,0x33,0x02,0x01,0x04,0x06 };
static const unsigned char CINE_HD422_CH[6]   = { 0x01,0x02,0x01,0x03,0x04,0x06 };
static const uint32_t CINE_K4_MN[6]  = { 0x000F0003u,0x000C0003u,0x000F0003u,0x000C0003u,0x000C0003u,0x000C0003u };
static const uint32_t CINE_K4_IDR[6] = { 0x0800001Eu,0x08000018u,0x0800001Eu,0x08000018u,0x08000018u,0x08000018u };
static const uint32_t CINE_HD_MN[5]  = { 0x001E0003u,0x00180003u,0x000F0003u,0x000C0003u,0x000C0003u };
static const uint32_t CINE_HD_IDR[5] = { 0x0400003Cu,0x04000030u,0x0400001Eu,0x04000018u,0x04000018u };
static const uint32_t CINE_HD_N[5]   = { 15u,12u,6u,6u,6u };
static const uint32_t CINE_TIERS[4][3] = {
    { 0x00172068u, 0x00002FAEu, 0x00031974u },  /* 100M */
    { 0x0022B09Cu, 0x00004785u, 0x0004A62Eu },  /* 150M */
    { 0x002E40D1u, 0x00005F5Du, 0x000632E9u },  /* 200M */
    { 0x003780FBu, 0x0000726Fu, 0x0007704Bu },  /* 240M */
};
static uint32_t hr_rd32(uint32_t pa)
{
    unsigned char b[4];
    if (hr_rd(pa, b, 4) != 0) return 0xFFFFFFFFu;
    return (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}
static int hr_wr32(uint32_t pa, uint32_t v)
{
    unsigned char b[4];
    b[0] = (unsigned char)(v & 0xFFu); b[1] = (unsigned char)((v >> 8) & 0xFFu);
    b[2] = (unsigned char)((v >> 16) & 0xFFu); b[3] = (unsigned char)((v >> 24) & 0xFFu);
    return hr_wr(pa, b, 4);
}
static uint32_t cine_gop_mn(uint32_t mn_stock, uint32_t n, uint32_t gop, int fnb)
{
    if (gop == 2u) return fnb ? ((mn_stock & 0xFFFF0000u) | 1u) : mn_stock;
    return ((gop == 1u && !fnb) ? 3u : 1u) | (n << 16);
}
static uint32_t cine_gop_idr(uint32_t idr_stock, uint32_t n, uint32_t gop)
{
    if (gop == 2u) return idr_stock;
    return (idr_stock & 0xFFFF0000u) | ((n * 2u) & 0xFFFFu);
}
/* 0/1/2 = 模式；3 = 关闭（原厂 prof）；-1 = 未知（比如与「1080 超采」共用 prof 时的中间态） */
static int cine_mode(void)
{
    unsigned char b[6];
    if (hr_rd(CINE_ROW_BASE + 0x25u, b, 6u) != 0) return -1;
    if (hr_eq(b, CINE_PROF_STK, 6u)) return 3;
    if (hr_eq(b, CINE_PROF_420, 6u)) return 0;
    if (hr_eq(b, CINE_PROF_422I, 6u)) return 1;
    if (hr_eq(b, CINE_PROF_822, 6u)) return 2;
    return -1;
}
static int cine_safe32(uint32_t pa, uint32_t a, uint32_t b)
{
    uint32_t v = hr_rd32(pa);
    return v == a || v == b;
}
static int cine_preflight(void)
{
    uint32_t r, k;
    for (r = 0; r < 6u; r++) {
        uint32_t rpa = CINE_ROW_BASE + r * CINE_ROW_STRIDE;
        uint32_t cpa = CINE_CH4K_BASE + r * CINE_CH_STRIDE;
        unsigned char pb[6], cb[6];
        uint32_t mn, id;
        if (hr_rd(rpa + 0x25u, pb, 6u) != 0 || hr_rd(cpa, cb, 6u) != 0) return -1;
        if (!(hr_eq(pb, CINE_PROF_STK, 6u) || hr_eq(pb, CINE_PROF_422I, 6u) || hr_eq(pb, CINE_PROF_420, 6u)
              || hr_eq(pb, CINE_PROF_822, 6u) || hr_eq(pb, HR_P_PROF, 6u))) return -1;
        if (!(hr_eq(cb, CINE_CH_STK, 6u) || hr_eq(cb, CINE_CH_422I, 6u) || hr_eq(cb, CINE_CH_420, 6u)
              || hr_eq(cb, CINE_CH_822, 6u))) return -1;
        mn = hr_rd32(rpa + 0x1Cu);
        id = hr_rd32(rpa + 0x20u);
        if (!(mn == CINE_K4_MN[r] || mn == 0x00010001u || mn == 0x00060001u || mn == 0x00060003u)) return -1;
        if (!(id == CINE_K4_IDR[r] || id == 0x08000001u || id == 0x0800000Cu)) return -1;
    }
    for (k = 0; k < 5u; k++) {
        uint32_t rpa = CINE_ROW_BASE + (10u + k) * CINE_ROW_STRIDE;
        uint32_t cpa = CINE_CHHD_BASE + k * CINE_CH_STRIDE;
        const unsigned char *hds = (k < 2u) ? CINE_HD42_STK : CINE_HD41_STK;
        unsigned char pb[6], cb[6];
        uint32_t mn, id, tv;
        if (hr_rd(rpa + 0x25u, pb, 6u) != 0 || hr_rd(cpa, cb, 6u) != 0) return -1;
        if (!(hr_eq(pb, hds, 6u) || hr_eq(pb, CINE_HD422_STK, 6u))) return -1;
        if (!(hr_eq(cb, CINE_CH_STK, 6u) || hr_eq(cb, CINE_HD422_CH, 6u))) return -1;
        mn = hr_rd32(rpa + 0x1Cu);
        id = hr_rd32(rpa + 0x20u);
        tv = hr_rd32(rpa + 0x38u);
        if (!(mn == CINE_HD_MN[k] || mn == (1u | (CINE_HD_N[k] << 16)) || mn == (3u | (CINE_HD_N[k] << 16)))) return -1;
        if (!(id == CINE_HD_IDR[k] || id == ((CINE_HD_IDR[k] & 0xFFFF0000u) | ((CINE_HD_N[k] * 2u) & 0xFFFFu)))) return -1;
        if (!(tv == 0x000BEBC1u || tv == 0x00172068u)) return -1;
    }
    return 0;
}
static int cine_apply(int on, uint32_t mode, uint32_t tier, uint32_t gop)
{
    uint32_t r, k;
    int k4_all_i, k4_no_b;
    uint32_t use_tier, use_gop;
    const unsigned char *p4, *c4;
    if (cine_preflight() != 0) return -1;
    k4_all_i = (on && mode == 1u);
    k4_no_b = (on && (mode == 0u || mode == 2u));
    use_tier = (!on || mode == 1u || mode == 2u) ? 0u : (tier < 4u ? tier : 0u);
    use_gop = on ? (gop < 3u ? gop : 0u) : 2u;
    p4 = (!on) ? CINE_PROF_STK : (mode == 0u) ? CINE_PROF_420 : (mode == 1u) ? CINE_PROF_422I : CINE_PROF_822;
    c4 = (!on) ? CINE_CH_STK : (mode == 0u) ? CINE_CH_420 : (mode == 1u) ? CINE_CH_422I : CINE_CH_822;
    for (r = 0; r < 6u; r++) {
        uint32_t rpa = CINE_ROW_BASE + r * CINE_ROW_STRIDE;
        uint32_t cpa = CINE_CH4K_BASE + r * CINE_CH_STRIDE;
        uint32_t mn = k4_all_i ? 0x00010001u : cine_gop_mn(CINE_K4_MN[r], 6u, use_gop, k4_no_b);
        uint32_t id = k4_all_i ? ((CINE_K4_IDR[r] & 0xFFFF0000u) | 1u) : cine_gop_idr(CINE_K4_IDR[r], 6u, use_gop);
        (void)hr_wr(rpa + 0x25u, p4, 6u);
        (void)hr_wr(cpa, c4, 6u);
        (void)hr_wr32(rpa + 0x1Cu, mn);
        (void)hr_wr32(rpa + 0x20u, id);
    }
    for (k = 0; k < 3u; k++) {
        uint32_t rr = (k == 0u) ? 0u : ((k == 1u) ? 1u : 4u);
        uint32_t rpa = CINE_ROW_BASE + rr * CINE_ROW_STRIDE;
        (void)hr_wr32(rpa + 0x38u, CINE_TIERS[use_tier][0]);
        (void)hr_wr32(rpa + 0x40u, CINE_TIERS[use_tier][1]);
        (void)hr_wr32(rpa + 0x48u, CINE_TIERS[use_tier][2]);
    }
    for (k = 0; k < 5u; k++) {
        uint32_t rpa = CINE_ROW_BASE + (10u + k) * CINE_ROW_STRIDE;
        uint32_t cpa = CINE_CHHD_BASE + k * CINE_CH_STRIDE;
        const unsigned char *hds = (k < 2u) ? CINE_HD42_STK : CINE_HD41_STK;
        (void)hr_wr(rpa + 0x25u, on ? CINE_HD422_STK : hds, 6u);
        (void)hr_wr(cpa, on ? CINE_HD422_CH : CINE_CH_STK, 6u);
        (void)hr_wr32(rpa + 0x1Cu, cine_gop_mn(CINE_HD_MN[k], CINE_HD_N[k], use_gop, 0));
        (void)hr_wr32(rpa + 0x20u, cine_gop_idr(CINE_HD_IDR[k], CINE_HD_N[k], use_gop));
        (void)hr_wr32(rpa + 0x38u, on ? 0x00172068u : 0x000BEBC1u);
        (void)hr_wr32(rpa + 0x3Cu, on ? 7u : 6u);
        (void)hr_wr32(rpa + 0x40u, on ? 0x00002FAEu : 0x00003937u);
        (void)hr_wr32(rpa + 0x44u, on ? 5u : 4u);
        (void)hr_wr32(rpa + 0x48u, on ? 0x00031974u : 0x0003D08Fu);
    }
    return 0;
}
static void cine_cycle_mode(volatile struct a7c2_state *s)
{
    int m = cine_mode();
    uint32_t nm = (m == 0) ? 1u : ((m == 1) ? 2u : ((m == 2) ? 3u : 0u));
    if (nm == 3u) { (void)cine_apply(0, 0u, 0u, 2u); return; }
    if (cine_apply(1, nm, s->cine_tier, s->cine_gop) != 0) {
        /* 预检不过（例如与「1080 超采」prof 状态冲突）→ 退回原厂再试一次 */
        (void)cine_apply(0, 0u, 0u, 2u);
        (void)cine_apply(1, nm, s->cine_tier, s->cine_gop);
    }
}
static void cine_cycle_tier(volatile struct a7c2_state *s)
{
    int m = cine_mode();
    s->cine_tier = (s->cine_tier + 1u) & 3u;
    if (m == 0) (void)cine_apply(1, 0u, s->cine_tier, s->cine_gop);
}
static void cine_cycle_gop(volatile struct a7c2_state *s)
{
    int m = cine_mode();
    s->cine_gop++;
    if (s->cine_gop > 2u) s->cine_gop = 0u;
    if (m == 0 || m == 1 || m == 2) (void)cine_apply(1, (uint32_t)m, s->cine_tier, s->cine_gop);
}

/* ================= v13：DCV 去拜耳 50%（Debayer Soft 50%）=================
 * 2.00 固件 /usr/sabin/dcv_psf_table_movie*.bin 三张反卷积表与 2.03 的 FNV-1a
 * 完全相同（已逐文件核对），算法照搬上游 cine422.c：
 *   读原表 → FNV 校验必须是原厂 → 每个记录按 1/2 取整缩放（中心项做守恒补偿）
 *   → 校验修正后的 FNV → 写到 /tmp/jiritsu/cine422/ → bind-mount 盖住原路径。
 * 失败任何一步都返回状态字符且不写；关闭时 umount 并校验恢复原厂 FNV。*/
#define DCV_DATA_OFF        144u
#define DCV_BUF_SZ          0x5000u
#define DCV_STOCK_FNV_MOV   0x05db01e5u
#define DCV_STOCK_FNV_4K    0x60f4c3eau
#define DCV_STOCK_FNV_BAY   0x4c57e1cfu
#define DCV_CORR_FNV_MOV    0x156f910cu
#define DCV_CORR_FNV_4K     0x5d72d40eu
#define DCV_CORR_FNV_BAY    0x37046986u

static const char *dcv_dst(int i) {
    return i == 0 ? "/usr/sabin/dcv_psf_table_movie.bin"
         : i == 1 ? "/usr/sabin/dcv_psf_table_movie_4k.bin"
                  : "/usr/sabin/dcv_psf_table_movie_bayer.bin";
}
static const char *dcv_src(int i) {
    return i == 0 ? "/tmp/jiritsu/cine422/dcv_psf_table_movie.bin"
         : i == 1 ? "/tmp/jiritsu/cine422/dcv_psf_table_movie_4k.bin"
                  : "/tmp/jiritsu/cine422/dcv_psf_table_movie_bayer.bin";
}
static uint32_t dcv_sz(int i) { return i == 2 ? 18288u : 10728u; }
static uint32_t dcv_stk_fnv(int i) { return i == 0 ? DCV_STOCK_FNV_MOV : (i == 1 ? DCV_STOCK_FNV_4K : DCV_STOCK_FNV_BAY); }
static uint32_t dcv_cor_fnv(int i) { return i == 0 ? DCV_CORR_FNV_MOV : (i == 1 ? DCV_CORR_FNV_4K : DCV_CORR_FNV_BAY); }

static uint32_t dcv_fnv(const unsigned char *p, uint32_t n)
{
    uint32_t h = 0x811C9DC5u;
    uint32_t i;
    for (i = 0; i < n; i++) h = (h ^ p[i]) * 0x01000193u;
    return h;
}

static int dcv_read_file(const char *path, unsigned char *buf, uint32_t want)
{
    long fd = sc3(5, (long)path, 0, 0);
    uint32_t pos = 0;
    int rc = 0;
    if (fd < 0) return -1;
    for (;;) {
        long r = sc3(3, fd, (long)(buf + pos), (long)(DCV_BUF_SZ - pos));
        if (r < 0) { rc = -1; break; }
        if (r == 0) break;
        pos += (uint32_t)r;
        if (pos >= DCV_BUF_SZ) { rc = -1; break; }
    }
    sc3(6, fd, 0, 0);
    return (rc == 0 && pos == want) ? 0 : -1;
}

static int dcv_write_file(const char *path, const unsigned char *buf, uint32_t len)
{
    long fd = sc3(5, (long)path, 0x241, 0644);
    uint32_t pos = 0;
    int rc = 0;
    if (fd < 0) return -1;
    while (pos < len) {
        long w = sc3(4, fd, (long)(buf + pos), (long)(len - pos));
        if (w <= 0) { rc = -1; break; }
        pos += (uint32_t)w;
    }
    sc3(6, fd, 0, 0);
    return rc;
}

static int32_t dcv_rnd_half(int32_t v)
{
    uint32_t a = (uint32_t)(v < 0 ? -v : v) * 2u + 2u;
    int32_t q = (int32_t)(a >> 2);
    return v < 0 ? -q : q;
}
static int32_t dcv_rd16(const unsigned char *p) { return (int32_t)(int16_t)(uint16_t)(p[0] | (p[1] << 8)); }
static void dcv_wr16(unsigned char *p, int32_t v) { p[0] = (unsigned char)(v & 0xff); p[1] = (unsigned char)((v >> 8) & 0xff); }

static int dcv_scale_rec(unsigned char *rec, uint32_t n, uint32_t centre)
{
    int32_t sum = 0, out_sum = 0;
    uint32_t k;
    int32_t c;
    for (k = 0; k < n; k++) {
        int32_t v = dcv_rd16(rec + 2 * k), sh = dcv_rnd_half(v);
        sum += v; out_sum += sh;
        dcv_wr16(rec + 2 * k, sh);
    }
    c = dcv_rd16(rec + 2 * centre) + dcv_rnd_half(sum) - out_sum;
    if (c < -32768 || c > 32767) return -1;
    dcv_wr16(rec + 2 * centre, c);
    return 0;
}

static int dcv_scale_table(unsigned char *buf, int i)
{
    uint32_t z, g;
    if (i < 2) {
        for (z = 0; z < 63u; z++)
            if (dcv_scale_rec(buf + DCV_DATA_OFF + z * 168u, 84u, 40u)) return -1;
    } else {
        for (g = 0; g < 3u; g++)
            for (z = 0; z < 63u; z++)
                if (dcv_scale_rec(buf + DCV_DATA_OFF + g * 6048u + z * 96u, 48u, g ? 12u : 22u)) return -1;
    }
    return 0;
}

static int dcv_stat_id(long nr, long arg, uint32_t id[4])
{
    uint32_t st[26];
    if (sc3(nr, arg, (long)st, 0) < 0) return -1;
    id[0] = st[0]; id[1] = st[1]; id[2] = st[24]; id[3] = st[25];
    return 0;
}

static int dcv_own_mount(int i)
{
    uint32_t a[4], b[4];
    if (dcv_stat_id(195, (long)dcv_src(i), a)) return 0;
    if (dcv_stat_id(195, (long)dcv_dst(i), b)) return 0;
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3];
}

/* v26：相机运行期 /usr/sabin 下三张表的实际 FNV 可能与解包固件/其他固件版本略有差异，
 * 之前硬编码 stock 哈希不符就直接返回 E5，导致功能完全不可用。
 * 这里对“未知但结构完整”的原厂表也允许做 50% 缩放，并用缩放后实际哈希做回读校验；
 * 同时要求数据区非零样本足够多，防止读取异常/全零块被当成有效表挂载。*/
static int dcv_stock_ok(const unsigned char *buf, int i)
{
    uint32_t n = dcv_sz(i), k, nz = 0;
    if (n < 1024u) return 0;
    for (k = 0; k < 144u; k++) if (buf[k]) nz++;
    if (nz < 4u) return 0;                 /* 头部至少应有非零字段 */
    nz = 0;
    for (k = 144u; k + 1u < n; k += 2u) {
        uint16_t v = (uint16_t)((uint16_t)buf[k] | ((uint16_t)buf[k + 1u] << 8));
        if (v) nz++;
    }
    (void)i;
    return nz >= 256u;                     /* 数据区非零 int16 过少则判为异常数据 */
}

static char dcv_apply_one(int i, int on, unsigned char *buf)
{
    uint32_t h, want;
    int known;
    if (dcv_read_file(dcv_dst(i), buf, dcv_sz(i))) return 'r';
    h = dcv_fnv(buf, dcv_sz(i));
    known = (h == dcv_stk_fnv(i));
    if (on) {
        if (dcv_own_mount(i)) return 'a';      /* 自己的挂载已在：幂等，绝不二次缩放 */
        if (h == dcv_cor_fnv(i)) return 'f';   /* 别的来源挂载了修正表，不覆盖 */
        if (!known && !dcv_stock_ok(buf, i)) return 'x';
        if (dcv_scale_table(buf, i)) return 'v';
        want = dcv_fnv(buf, dcv_sz(i));
        if (known) {
            if (want != dcv_cor_fnv(i)) return 'v';
        } else if (want == h) {
            return 'v';
        }
        if (dcv_write_file(dcv_src(i), buf, dcv_sz(i))) return 'w';
        if (sc5(21, (long)dcv_src(i), (long)dcv_dst(i), 0, 4096, 0) < 0) return 'e';
        if (dcv_read_file(dcv_dst(i), buf, dcv_sz(i)) || dcv_fnv(buf, dcv_sz(i)) != want || !dcv_own_mount(i)) {
            sc3(52, (long)dcv_dst(i), 2, 0);
            return 'v';
        }
        return 'm';
    } else {
        if (!dcv_own_mount(i)) {
            if (known) return 's';
            if (h == dcv_cor_fnv(i)) return 'f';
            return 's';
        }
        sc3(52, (long)dcv_dst(i), 2, 0);
        if (dcv_own_mount(i)) return 'v';
        if (dcv_read_file(dcv_dst(i), buf, dcv_sz(i))) return 'v';
        return 'u';
    }
}

static void dcv_apply(int want_on, char out[3])
{
    long mbuf;
    int i;
    out[0] = out[1] = out[2] = 'o';
    mbuf = sc6(192, 0, DCV_BUF_SZ, 3, 0x22, -1, 0);
    if (mbuf < 0 && mbuf > -4096) return;
    if (want_on) {
        /* v24：/tmp/jiritsu 在纯 SD 启动时不一定存在（以前只有 USB jiritsu 通道创建它），
         * 缺父目录会导致 mkdir 子目录/写临时表失败 → 去拜耳 50% 点了没反应。这里自带兜底。*/
        (void)sc3(39, (long)"/tmp/jiritsu", 0777, 0);
        (void)sc3(39, (long)"/tmp/jiritsu/cine422", 0755, 0);
    }
    for (i = 0; i < 3; i++) out[i] = dcv_apply_one(i, want_on, (unsigned char *)mbuf);
    sc3(91, mbuf, DCV_BUF_SZ, 0);
}

/* ================= v13：录像降噪关闭（CAMNRMOV 块 1）=================
 * 2.00 地址（对 2.03 整体 −0x1004 后逐字段核对）：
 *   GOT 槽位 0x046564E8 = 0x643EB9A0、CS 指针 0x045FA0EC = 0x643EB9A0、
 *   NTSC id 0x0003002E @0x045F9B78、PAL id 0x000300D7 @0x045F9E2C、is_pal @0x04543D25。
 * 做法（照搬上游）：确认工作块与 Backup 里的 live 副本逐字节相同（guard，不符不写），
 * 把工作块前 6 字节清 0（NR 关），再把 CS 指针指向 live 副本；关闭时原样写回。
 * 备份区 2.00 的偏移未知：先试 2.03 的 NTSC/PAL 偏移，再在 0x02E80000 起 1MB 内
 * 按内容（0x3100 字节全等）扫描定位，找不到就返回 'b' 不做任何写入。*/
#define NR_GOT_SLOT_PA   0x046564E8u
#define NR_CS_PTR_PA     0x045FA0ECu
#define NR_CS_ID_NTSC_PA 0x045F9B78u
#define NR_CS_ID_PAL_PA  0x045F9E2Cu
#define NR_CS_IS_PAL_PA  0x04543D25u
#define NR_CS_ID_NTSC    0x0003002Eu
#define NR_CS_ID_PAL     0x000300D7u
#define NR_WORK_VA       0x643EB9A0u
#define NR_WORK_PA       0x043EB9A0u
#define NR_WORK_LEN      0x3100u
#define NR_BK_RAM_PA     0x02E80000u
#define NR_BK_NTSC_OFF   0x00038348u
#define NR_BK_PAL_OFF    0x0004CD14u
#define NR_BK_SCAN_LEN   0x00100000u
#define NR_SCAN_CHUNK    0x7000u
#define NR_BUF_SZ        0xB000u

static int nr_rd32(uint32_t pa, uint32_t *out)
{
    unsigned char b[4];
    if (hr_rd(pa, b, 4u) != 0) return -1;
    *out = (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
    return 0;
}
static int nr_wr32(uint32_t pa, uint32_t v)
{
    unsigned char b[4];
    b[0] = (unsigned char)(v & 0xff);
    b[1] = (unsigned char)((v >> 8) & 0xff);
    b[2] = (unsigned char)((v >> 16) & 0xff);
    b[3] = (unsigned char)((v >> 24) & 0xff);
    return hr_wr(pa, b, 4u);
}

static int nr_bytes_eq(const unsigned char *a, const unsigned char *b, uint32_t n)
{
    uint32_t i;
    for (i = 0; i < n; i++) if (a[i] != b[i]) return 0;
    return 1;
}

static int nr_match_at(const unsigned char *work, uint32_t pa, unsigned char *tmp)
{
    if (hr_rd(pa, tmp, NR_WORK_LEN) != 0) return 0;
    return nr_bytes_eq(work, tmp, NR_WORK_LEN);
}

static uint32_t nr_find_bk(const unsigned char *work, unsigned char *tmp)
{
    uint32_t c0 = NR_BK_RAM_PA + NR_BK_NTSC_OFF;
    uint32_t c1 = NR_BK_RAM_PA + NR_BK_PAL_OFF;
    uint32_t base, off;
    if (nr_match_at(work, c0, tmp)) return c0;
    if (nr_match_at(work, c1, tmp)) return c1;
    for (base = NR_BK_RAM_PA; base + NR_SCAN_CHUNK <= NR_BK_RAM_PA + NR_BK_SCAN_LEN; base += 0x4000u) {
        if (hr_rd(base, tmp, NR_SCAN_CHUNK) != 0) continue;
        for (off = 0; off + NR_WORK_LEN <= NR_SCAN_CHUNK; off++) {
            if (tmp[off] == work[0] && tmp[off + 1u] == work[1u] &&
                tmp[off + 2u] == work[2u] && tmp[off + 3u] == work[3u] &&
                nr_bytes_eq(work, tmp + off, NR_WORK_LEN)) {
                return base + off;
            }
        }
    }
    return 0u;
}

static char nr_set(volatile struct a7c2_state *s, int want_off)
{
    long mbuf;
    unsigned char *work, *tmp;
    if (want_off) {
        uint32_t got = 0, cs = 0, idn = 0, idp = 0, isp = 0;
        unsigned char pb[1];
        uint32_t bk_pa, live_va, w0, w4;
        if (s->nr_active) return 'a';
        if (nr_rd32(NR_GOT_SLOT_PA, &got) || got != NR_WORK_VA) return 'x';
        if (nr_rd32(NR_CS_PTR_PA, &cs) || cs != NR_WORK_VA) return 'x';
        if (nr_rd32(NR_CS_ID_NTSC_PA, &idn) || idn != NR_CS_ID_NTSC) return 'x';
        if (nr_rd32(NR_CS_ID_PAL_PA, &idp) || idp != NR_CS_ID_PAL) return 'x';
        if (hr_rd(NR_CS_IS_PAL_PA, pb, 1u) != 0 || pb[0] > 1u) return 'x';
        isp = pb[0];
        mbuf = sc6(192, 0, NR_BUF_SZ, 3, 0x22, -1, 0);
        if (mbuf < 0 && mbuf > -4096) return 'm';
        work = (unsigned char *)mbuf;
        tmp = work + NR_WORK_LEN;
        if (hr_rd(NR_WORK_PA, work, NR_WORK_LEN) != 0) { sc3(91, mbuf, NR_BUF_SZ, 0); return 'r'; }
        w0 = (uint32_t)work[0] | ((uint32_t)work[1] << 8) | ((uint32_t)work[2] << 16) | ((uint32_t)work[3] << 24);
        w4 = (uint32_t)work[4] | ((uint32_t)work[5] << 8) | ((uint32_t)work[6] << 16) | ((uint32_t)work[7] << 24);
        bk_pa = nr_find_bk(work, tmp);
        sc3(91, mbuf, NR_BUF_SZ, 0);
        if (!bk_pa) return 'b';
        if (((w0 & 0xffu) > 1u) || (((w0 >> 8) & 0xffu) > 1u) || (((w0 >> 16) & 0xffu) > 1u) || (((w0 >> 24) & 0xffu) > 1u)) return 'x';
        if (((w4 & 0xffu) > 1u) || (((w4 >> 8) & 0xffu) > 1u)) return 'x';
        live_va = bk_pa + 0x60000000u;
        if (nr_wr32(NR_CS_PTR_PA, live_va) < 0) return 'e';
        if (nr_wr32(NR_WORK_PA, 0u) < 0 || nr_wr32(NR_WORK_PA + 4u, w4 & 0xFFFF0000u) < 0) {
            (void)nr_wr32(NR_WORK_PA, w0);
            (void)nr_wr32(NR_WORK_PA + 4u, w4);
            (void)nr_wr32(NR_CS_PTR_PA, NR_WORK_VA);
            return 'e';
        }
        s->nr_saved0 = w0;
        s->nr_saved4 = w4;
        s->cs_live_va = live_va;
        s->nr_active = 1u;
        return 'o';
    } else {
        uint32_t cs = 0;
        if (!s->nr_active) return 's';
        (void)nr_wr32(NR_WORK_PA, s->nr_saved0);
        (void)nr_wr32(NR_WORK_PA + 4u, s->nr_saved4);
        if (!nr_rd32(NR_CS_PTR_PA, &cs) && cs == s->cs_live_va) {
            (void)nr_wr32(NR_CS_PTR_PA, NR_WORK_VA);
        }
        s->nr_active = 0u;
        s->cs_live_va = 0u;
        return 's';
    }
}

static int dcv_all_on(const char out[3])
{
    int i;
    for (i = 0; i < 3; i++) if (out[i] != 'a' && out[i] != 'm') return 0;
    return 1;
}

static uint32_t dcv_fail_code(const char out[3])
{
    for (int i = 0; i < 3; i++) {
        char c = out[i];
        if (c == 'r') return 1u;   /* 读原厂表失败 */
        if (c == 'w') return 2u;   /* 写 /tmp 临时表失败 */
        if (c == 'e') return 3u;   /* bind mount 失败 */
        if (c == 'v') return 4u;   /* 回读/FNV 校验失败 */
        if (c == 'x') return 5u;   /* 原厂表哈希不符 */
        if (c == 'f') return 6u;   /* mount 被占用/非本 mod 挂载 */
    }
    for (int i = 0; i < 3; i++) if (out[i] != 'a' && out[i] != 'm' && out[i] != 's') return 7u;
    return 0u;
}

static void dcv_toggle(volatile struct a7c2_state *s)
{
    char out[3];
    int want = (s->dcv_on == 0u) ? 1 : 0;
    dcv_apply(want, out);
    s->dcv_on = (uint32_t)dcv_all_on(out);
    if (want) s->dcv_err = s->dcv_on ? 0u : dcv_fail_code(out);
    else if (s->dcv_on == 0u && dcv_fail_code(out) == 0u) s->dcv_err = 0u;
}
static void nr_toggle(volatile struct a7c2_state *s)
{
    int want_off = (s->nr_off == 0u) ? 1 : 0;
    char rc = nr_set(s, want_off);
    if (want_off) s->nr_off = (rc == 'o' || rc == 'a') ? 1u : 0u;
    else s->nr_off = (rc == 's') ? 0u : 1u;
}

/* ================= v14：6K-1080 超采（HD1080_SITES 的 2.00 移植）=================
 * 2.03 的 9 个位点里 2.00 能逐字节对上的：
 *   APL0  0x0393BEAA 8B、IMOLA 0x03A10F90 26B（与「1080 超采」共用，字节一致）
 *   imola_input_chroma 0x03691ABE 2B {00,23}→{01,23}（2.03 同指令在 0x03691ACE，代码长 0x10）
 *   静态 YC 映射表 2 组：0x03E7A342 / 0x03EADF78：95 02 00 00 01 00 00 00→d9 02 00 00 00 00 00 00
 * 运行期 YC 池（2.03 在 0x043E3AF4/3B3C/3B60，bss 区）：2.00 无静态可对，改为运行期在
 * bss 区 0x040D6800..0x04587400 按 8 字节内容扫描，找到几条改几条（1..8 条才动手）。
 * 全部位点 preflight 必须为 stock 或 patched，任何一步失败回滚；OFF 逆操作。*/
#define K6_PA_APL0    0x0393BEAAu
#define K6_PA_IMOLA   0x03A10F90u
#define K6_PA_CHROMA2 0x03691ABEu
#define K6_PA_YC_A    0x03E7A342u
#define K6_PA_YC_B    0x03EADF78u
#define K6_SCAN_LO    0x040D6800u
#define K6_SCAN_HI    0x04587400u
#define K6_CHUNK      0x4000u

static const unsigned char K6_YC_S[8] = { 0x95,0x02,0x00,0x00,0x01,0x00,0x00,0x00 };
static const unsigned char K6_YC_P[8] = { 0xD9,0x02,0x00,0x00,0x00,0x00,0x00,0x00 };
static const unsigned char K6_C2_S[2] = { 0x00,0x23 };
static const unsigned char K6_C2_P[2] = { 0x01,0x23 };

static int k6_scan_fix(const unsigned char pat[8], const unsigned char rep[8], int *out_n)
{
    long mbuf = sc6(192, 0, K6_CHUNK, 3, 0x22, -1, 0);
    unsigned char *buf;
    uint32_t base;
    int n = 0;
    if (mbuf < 0 && mbuf > -4096) return -1;
    buf = (unsigned char *)mbuf;
    for (base = K6_SCAN_LO; base < K6_SCAN_HI; base += K6_CHUNK - 8u) {
        uint32_t len = K6_CHUNK;
        uint32_t off, end;
        if (base + len > K6_SCAN_HI) len = K6_SCAN_HI - base;
        if (hr_rd(base, buf, len) != 0) continue;
        end = len - 8u + 1u;
        for (off = 0; off < end; off++) {
            if (buf[off] == pat[0] && buf[off + 1u] == pat[1u] && buf[off + 2u] == pat[2u] &&
                buf[off + 3u] == pat[3u] && buf[off + 4u] == pat[4u] && buf[off + 5u] == pat[5u] &&
                buf[off + 6u] == pat[6u] && buf[off + 7u] == pat[7u]) {
                if (hr_wr(base + off, rep, 8u) == 0) {
                    n++;
                    if (n >= 8) { sc3(91, mbuf, K6_CHUNK, 0); *out_n = n; return 0; }
                }
            }
        }
    }
    sc3(91, mbuf, K6_CHUNK, 0);
    *out_n = n;
    return 0;
}

static int k6_apply(int on)
{
    int n = 0, i;
    /* 1) 静态 YC 表（2 组） */
    if (on) {
        {
            unsigned char b[8];
            if (hr_rd(K6_PA_YC_A, b, 8) != 0) return -1;
            if (!hr_eq(b, K6_YC_S, 8) && !hr_eq(b, K6_YC_P, 8)) return -1;
            if (hr_rd(K6_PA_YC_B, b, 8) != 0) return -1;
            if (!hr_eq(b, K6_YC_S, 8) && !hr_eq(b, K6_YC_P, 8)) return -1;
            if (hr_rd(K6_PA_CHROMA2, b, 2) != 0) return -1;
            if (!hr_eq(b, K6_C2_S, 2) && !hr_eq(b, K6_C2_P, 2)) return -1;
            if (!hr_safe(K6_PA_APL0, HR_S_APL0, HR_P_APL0, 8)) return -1;
            if (!hr_safe(K6_PA_IMOLA, HR_S_IMOLA, HR_P_IMOLA, 26)) return -1;
        }
        /* 先扫运行期，找不够就什么都不写 */
        if (hr_wr(K6_PA_YC_A, K6_YC_P, 8) != 0) goto rollback;
        if (hr_wr(K6_PA_YC_B, K6_YC_P, 8) != 0) goto rollback;
        if (hr_wr(K6_PA_CHROMA2, K6_C2_P, 2) != 0) goto rollback;
        if (hr_wr(K6_PA_APL0, HR_P_APL0, 8) != 0) goto rollback;
        if (hr_wr(K6_PA_IMOLA, HR_P_IMOLA, 26) != 0) goto rollback;
        if (k6_scan_fix(K6_YC_S, K6_YC_P, &n) != 0) goto rollback;
        if (n < 1) goto rollback;
        return 0;
    } else {
        (void)k6_scan_fix(K6_YC_P, K6_YC_S, &n);
        {
            unsigned char b[26];
            if (hr_rd(K6_PA_YC_A, b, 8) == 0 && hr_eq(b, K6_YC_P, 8)) (void)hr_wr(K6_PA_YC_A, K6_YC_S, 8);
            if (hr_rd(K6_PA_YC_B, b, 8) == 0 && hr_eq(b, K6_YC_P, 8)) (void)hr_wr(K6_PA_YC_B, K6_YC_S, 8);
            if (hr_rd(K6_PA_CHROMA2, b, 2) == 0 && hr_eq(b, K6_C2_P, 2)) (void)hr_wr(K6_PA_CHROMA2, K6_C2_S, 2);
            if (hr_rd(K6_PA_APL0, b, 8) == 0 && hr_eq(b, HR_P_APL0, 8) && hr_state_hd() != 1)
                (void)hr_wr(K6_PA_APL0, HR_S_APL0, 8);
            if (hr_rd(K6_PA_IMOLA, b, 26) == 0 && hr_eq(b, HR_P_IMOLA, 26) && hr_state_hd() != 1)
                (void)hr_wr(K6_PA_IMOLA, HR_S_IMOLA, 26);
        }
        return 0;
    }
rollback:
    for (i = 0; i < 2; i++) {
        unsigned char b[8];
        uint32_t pa = i ? K6_PA_YC_B : K6_PA_YC_A;
        if (hr_rd(pa, b, 8) == 0 && hr_eq(b, K6_YC_P, 8)) (void)hr_wr(pa, K6_YC_S, 8);
    }
    {
        unsigned char b[26];
        if (hr_rd(K6_PA_CHROMA2, b, 2) == 0 && hr_eq(b, K6_C2_P, 2)) (void)hr_wr(K6_PA_CHROMA2, K6_C2_S, 2);
        if (hr_rd(K6_PA_APL0, b, 8) == 0 && hr_eq(b, HR_P_APL0, 8) && hr_state_hd() != 1) (void)hr_wr(K6_PA_APL0, HR_S_APL0, 8);
        if (hr_rd(K6_PA_IMOLA, b, 26) == 0 && hr_eq(b, HR_P_IMOLA, 26) && hr_state_hd() != 1) (void)hr_wr(K6_PA_IMOLA, HR_S_IMOLA, 26);
        (void)k6_scan_fix(K6_YC_P, K6_YC_S, &n);
    }
    return -1;
}

static void k6_toggle(volatile struct a7c2_state *s)
{
    if (s->k6_on) {
        (void)k6_apply(0);
        s->k6_on = 0u;
    } else {
        if (hr_state_hd() == 1) hr_apply_hd(0);
        s->k6_on = (k6_apply(1) == 0) ? 1u : 0u;
    }
}

static void hr_hd_toggle_s(volatile struct a7c2_state *s)
{
    int want = (hr_state_hd() != 1) ? 1 : 0;
    if (want && s->k6_on) {
        (void)k6_apply(0);
        s->k6_on = 0u;
    }
    hr_apply_hd(want);
}

/* ---- v15/v17: OpenGate 3:2（全高 4036 行读出的 squeezed 4K24p）
 * 在 v15 test21 位点之外补齐：
 *   1) sensor timing ROM 的 VMAX：NTSC 4K24 2860->3400，PAL 4K25 2740->3260
 *   2) S-Ele Refresh 致命断言 0x6393c808 (str r7,[r7,#0]) -> NOP，及对象 +0xEE|0x40 guard
 *   3) 运行期 rt_t18/rt_t40 副本扫描：mode28 的 VMAX/帧周期同步改到 3400
 *   4) 运行期 timing 副本 (836,1718)/(823,1718) -> (707,2030)/(696,2030)
 * 任一预检不过不写；写入失败全部回滚。 */
#define OG_GOT_SLOT_PA 0x046565C8u
#define OG_GUARD_OFF   0xEEu
#define OG_GUARD_BIT   0x40u
#define OG_SCAN_LO     0x040D6800u
#define OG_SCAN_HI     0x04587400u
#define OG_SCAN_CHUNK  0x4000u

static uint16_t og_le16(const unsigned char *p)
{
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}
static uint32_t og_le32(const unsigned char *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static void og_put16(unsigned char *p, uint16_t v)
{
    p[0] = (unsigned char)(v & 0xffu); p[1] = (unsigned char)(v >> 8);
}
static void og_put32(unsigned char *p, uint32_t v)
{
    p[0] = (unsigned char)(v & 0xffu); p[1] = (unsigned char)((v >> 8) & 0xffu);
    p[2] = (unsigned char)((v >> 16) & 0xffu); p[3] = (unsigned char)((v >> 24) & 0xffu);
}
static int og_is_t18(const unsigned char *p, int want_new)
{
    /* +0x08/+0x0A 的 0x80 字段：按 32 位或 16 位布局都接受（后面字段已足够唯一） */
    if (og_le32(p + 4u) != 0x0E96u) return 0;
    if (og_le32(p + 8u) != 0x80u && og_le16(p + 0x0Au) != 0x80u) return 0;
    if (og_le16(p + 0x14u) != 2u) return 0;
    if (want_new) {
        return og_le16(p + 0x10u) == 1699u && og_le16(p + 0x18u) == 1700u &&
               og_le32(p + 0x24u) == 0x0060D7ABu;
    }
    return og_le16(p + 0x10u) == 1429u && og_le16(p + 0x18u) == 1430u &&
           og_le32(p + 0x24u) == 0x0051762Bu;
}
static int og_match8(const unsigned char *p, const unsigned char *pat)
{
    for (int i = 0; i < 8; i++) if (p[i] != pat[i]) return 0;
    return 1;
}
/* ---- v18: 1080p OpenGate 静态别名补丁 ----
 * index19 = HD24 (driver mode 0x07, 原列17/timing row19)。开启时把列映射改为 14，
 * 并把 row19 的完整 24 字节时序克隆成 row28 的新 OpenGate 参数（VMAX 3400, pair 707/2030）。
 * 关闭时按原字节恢复。 */
static const unsigned char OG_HD_TIM_OLD[24] = {
    0x00,0x00,0x00,0x00,0xC7,0x01,0x00,0x00,0xE4,0x0C,0x00,0x00,
    0x00,0x00,0x00,0x00,0x8E,0x03,0x00,0x00,0x82,0x04,0x00,0x00 };
static const unsigned char OG_HD_TIM_NEW[24] = {
    0x00,0x00,0x00,0x00,0x0D,0x02,0x00,0x00,0x48,0x0D,0x00,0x00,
    0x00,0x00,0x00,0x00,0xC3,0x02,0x00,0x00,0xEE,0x07,0x00,0x00 };
static const unsigned char OG_HD_PAIR_OLD[8] = {0x8E,0x03,0x00,0x00,0x82,0x04,0x00,0x00};
static const unsigned char OG_HD_PAIR_NEW[8] = {0xC3,0x02,0x00,0x00,0xEE,0x07,0x00,0x00};
#define OG_HD_COL_PA   0x03E90CD4u
#define OG_HD_TIM_PA   0x03E916D8u
#define OG_HD_COL_OLD  0x11u
#define OG_HD_COL_NEW  0x0Eu

/* mode: 0=预检(只读), 1=写新值, 2=写回旧值 */
static int og_hd_static(long mem, int mode)
{
    unsigned char b;
    uint32_t i;
    if (hr_rd_fd(mem, OG_HD_COL_PA, &b, 1u) != 0) return -1;
    if (b != OG_HD_COL_OLD && b != OG_HD_COL_NEW) return -1;
    for (i = 0; i < 24u; i++) {
        if (hr_rd_fd(mem, OG_HD_TIM_PA + i, &b, 1u) != 0) return -1;
        if (b != OG_HD_TIM_OLD[i] && b != OG_HD_TIM_NEW[i]) return -1;
    }
    if (mode == 0) return 0;
    {
        unsigned char want_col = (mode == 1) ? OG_HD_COL_NEW : OG_HD_COL_OLD;
        if (hr_rd_fd(mem, OG_HD_COL_PA, &b, 1u) != 0) return -1;
        if (b != want_col && hr_wr_fd(mem, OG_HD_COL_PA, &want_col, 1u) != 0) return -1;
    }
    for (i = 0; i < 24u; i++) {
        const unsigned char *want = (mode == 1) ? OG_HD_TIM_NEW : OG_HD_TIM_OLD;
        if (hr_rd_fd(mem, OG_HD_TIM_PA + i, &b, 1u) != 0) return -1;
        if (b != want[i] && hr_wr_fd(mem, OG_HD_TIM_PA + i, &want[i], 1u) != 0) return -1;
    }
    return 0;
}

static int og_is_hd_old(const unsigned char *p)
{
    if (og_le32(p + 4u) != 0x0E96u) return 0;
    if (og_le32(p + 8u) != 0x80u && og_le16(p + 0x0Au) != 0x80u) return 0;
    if (og_le16(p + 0x14u) != 2u) return 0;
    return og_le16(p + 0x10u) == 1649u && og_le16(p + 0x18u) == 1650u;
}

static int og_hd_rt_restore(volatile struct a7c2_state *s, long mem)
{
    uint32_t i;
    unsigned char t[4];
    for (i = 0; i < s->og_hd_n && i < OG_HD_MAX; i++) {
        uint32_t pa = s->og_hd_pa[i];
        og_put32(t, s->og_hd_old10[i]);
        if (hr_wr_fd(mem, pa + 0x10u, t, 4u) != 0) return -1;
        og_put32(t, s->og_hd_old18[i]);
        if (hr_wr_fd(mem, pa + 0x18u, t, 4u) != 0) return -1;
        og_put32(t, s->og_hd_old24[i]);
        if (hr_wr_fd(mem, pa + 0x24u, t, 4u) != 0) return -1;
    }
    for (i = 0; i < s->og_hd_pair_n && i < OG_HD_MAX; i++) {
        if (hr_wr_fd(mem, s->og_hd_pair_pa[i], OG_HD_PAIR_OLD, 8u) != 0) return -1;
    }
    return 0;
}

static int og_hd_rt_reapply(volatile struct a7c2_state *s, long mem)
{
    uint32_t i;
    unsigned char t[4];
    for (i = 0; i < s->og_hd_n && i < OG_HD_MAX; i++) {
        uint32_t pa = s->og_hd_pa[i];
        og_put16(t, 1699u);
        if (hr_wr_fd(mem, pa + 0x10u, t, 2u) != 0) return -1;
        og_put16(t, 1700u);
        if (hr_wr_fd(mem, pa + 0x18u, t, 2u) != 0) return -1;
        if (((s->og_hd_old18[i] >> 16) & 0xFFFFu) == 1650u)
            (void)hr_wr_fd(mem, pa + 0x1Au, t, 2u);
        og_put32(t, 0x0060D7ABu);
        if (hr_wr_fd(mem, pa + 0x24u, t, 4u) != 0) return -1;
    }
    for (i = 0; i < s->og_hd_pair_n && i < OG_HD_MAX; i++) {
        if (hr_wr_fd(mem, s->og_hd_pair_pa[i], OG_HD_PAIR_NEW, 8u) != 0) return -1;
    }
    return 0;
}

/* v28：运行期 timing pair 必须连同所在 24B 时序行一起校验，不能只按 8 字节值全局替换。
 * 静态固件里 HD pair (910,1154) 就存在非 timing 行的伪命中 0x03E91B38；v27 之前会把这类
 * 无关结构一起改写，正是点 OpenGate 1080p 直接重启的根因之一。*/
static int og_ntsc_pair_row(const unsigned char *q)
{
    if (og_le32(q - 16u) != 0u) return 0;
    if (og_le32(q - 12u) != 525u) return 0;
    return og_le32(q - 8u) == 2860u || og_le32(q - 8u) == 2740u;
}

static int og_hd_pair_row(const unsigned char *q)
{
    if (og_le32(q - 16u) != 0u) return 0;
    if (og_le32(q - 12u) != 455u) return 0;
    if (og_le32(q - 4u) != 0u) return 0;
    return og_le32(q - 8u) == 2640u || og_le32(q - 8u) == 3300u;
}

/* mode: 0=只统计旧值（不改），1=旧->新，2=新->旧；hd=1 同时处理 HD24 别名索引 */
static int og_rt_scan(int mode, int hd, long mem, int *out_t18, int *out_pair, int *out_hd)
{
    static const unsigned char P_NTSC[8] = {0x44,0x03,0x00,0x00,0xB6,0x06,0x00,0x00};
    static const unsigned char S_NTSC[8] = {0xC3,0x02,0x00,0x00,0xEE,0x07,0x00,0x00};
    static const unsigned char P_PAL[8]  = {0x37,0x03,0x00,0x00,0xB6,0x06,0x00,0x00};
    static const unsigned char S_PAL[8]  = {0xB8,0x02,0x00,0x00,0xEE,0x07,0x00,0x00};
    long mbuf = sc6(192, 0, OG_SCAN_CHUNK, 3, 0x22, -1, 0);
    unsigned char *buf;
    uint32_t base;
    int n18 = 0, np = 0, nhd = 0, rc = 0;
    volatile struct a7c2_state *s = A7C2_STATE;
    if (mbuf < 0 && mbuf > -4096) return -1;
    buf = (unsigned char *)mbuf;
    if (mode == 1 && hd) { s->og_hd_n = 0u; s->og_hd_pair_n = 0u; }
    if (mode == 2 && hd) {
        if (og_hd_rt_restore(s, mem) != 0) { rc = -1; goto out; }
    }
    for (base = OG_SCAN_LO; base < OG_SCAN_HI; base += OG_SCAN_CHUNK - 0x40u) {
        uint32_t len = OG_SCAN_CHUNK, off, end;
        if (base + len > OG_SCAN_HI) len = OG_SCAN_HI - base;
        if (hr_rd_fd(mem, base, buf, len) != 0) continue;
        end = (len >= 0x34u) ? (len - 0x34u + 1u) : 0u;
        for (off = 0; off < end; off++) {
            unsigned char *q = buf + off;
            if (mode == 0) {
                if (og_is_t18(q, 0)) n18++;
            } else if (mode == 1) {
                if (og_is_t18(q, 0)) {
                    unsigned char t[4];
                    og_put16(t, 1699u);
                    if (hr_wr_fd(mem, base + off + 0x10u, t, 2u) != 0) { rc = -1; goto out; }
                    og_put16(t, 1700u);
                    if (hr_wr_fd(mem, base + off + 0x18u, t, 2u) != 0) { rc = -1; goto out; }
                    if (og_le16(q + 0x1Au) == 1430u)
                        (void)hr_wr_fd(mem, base + off + 0x1Au, t, 2u);
                    og_put32(t, 0x0060D7ABu);
                    if (hr_wr_fd(mem, base + off + 0x24u, t, 4u) != 0) { rc = -1; goto out; }
                    n18++;
                }
            } else {
                if (og_is_t18(q, 1)) {
                    unsigned char t[4];
                    og_put16(t, 1429u);
                    if (hr_wr_fd(mem, base + off + 0x10u, t, 2u) != 0) { rc = -1; goto out; }
                    og_put16(t, 1430u);
                    if (hr_wr_fd(mem, base + off + 0x18u, t, 2u) != 0) { rc = -1; goto out; }
                    if (og_le16(q + 0x1Au) == 1700u)
                        (void)hr_wr_fd(mem, base + off + 0x1Au, t, 2u);
                    og_put32(t, 0x0051762Bu);
                    if (hr_wr_fd(mem, base + off + 0x24u, t, 4u) != 0) { rc = -1; goto out; }
                    n18++;
                }
            }
            if (mode == 0) {
                if (og_is_hd_old(q)) nhd++;
            } else if (mode == 1 && hd) {
                if (og_is_hd_old(q)) {
                    uint32_t idx = s->og_hd_n;
                    if (idx < OG_HD_MAX) {
                        s->og_hd_pa[idx] = base + off;
                        s->og_hd_old10[idx] = og_le32(q + 0x10u);
                        s->og_hd_old18[idx] = og_le32(q + 0x18u);
                        s->og_hd_old24[idx] = og_le32(q + 0x24u);
                        s->og_hd_n = idx + 1u;
                    }
                    {
                        unsigned char t[4];
                        og_put16(t, 1699u);
                        if (hr_wr_fd(mem, base + off + 0x10u, t, 2u) != 0) { rc = -1; goto out; }
                        og_put16(t, 1700u);
                        if (hr_wr_fd(mem, base + off + 0x18u, t, 2u) != 0) { rc = -1; goto out; }
                        if (og_le16(q + 0x1Au) == 1650u)
                            (void)hr_wr_fd(mem, base + off + 0x1Au, t, 2u);
                        og_put32(t, 0x0060D7ABu);
                        if (hr_wr_fd(mem, base + off + 0x24u, t, 4u) != 0) { rc = -1; goto out; }
                    }
                    nhd++;
                }
            }
            if (mode == 0) {
                if (off >= 16u && og_ntsc_pair_row(q)) {
                    if (og_match8(q, P_NTSC) || og_match8(q, P_PAL)) np++;
                    else if (hd && og_hd_pair_row(q) && og_match8(q, OG_HD_PAIR_OLD)) np++;
                }
            } else if (mode == 1) {
                if (off >= 16u && og_ntsc_pair_row(q) && og_match8(q, P_NTSC)) {
                    if (hr_wr_fd(mem, base + off, S_NTSC, 8u) != 0) { rc = -1; goto out; }
                    np++;
                } else if (off >= 16u && og_ntsc_pair_row(q) && og_match8(q, P_PAL)) {
                    if (hr_wr_fd(mem, base + off, S_PAL, 8u) != 0) { rc = -1; goto out; }
                    np++;
                } else if (hd && off >= 16u && og_hd_pair_row(q) && og_match8(q, OG_HD_PAIR_OLD)) {
                    uint32_t idx = s->og_hd_pair_n;
                    if (idx < OG_HD_MAX) {
                        s->og_hd_pair_pa[idx] = base + off;
                        s->og_hd_pair_n = idx + 1u;
                    }
                    if (hr_wr_fd(mem, base + off, OG_HD_PAIR_NEW, 8u) != 0) { rc = -1; goto out; }
                    np++;
                }
            } else {
                if (og_match8(q, S_NTSC)) {
                    if (hr_wr_fd(mem, base + off, P_NTSC, 8u) != 0) { rc = -1; goto out; }
                    np++;
                } else if (og_match8(q, S_PAL)) {
                    if (hr_wr_fd(mem, base + off, P_PAL, 8u) != 0) { rc = -1; goto out; }
                    np++;
                }
            }
        }
    }
out:
    sc3(91, mbuf, OG_SCAN_CHUNK, 0);
    if (out_t18) *out_t18 = n18;
    if (out_pair) *out_pair = np;
    if (out_hd) *out_hd = nhd;
    return rc;
}

static int og_apply_fd(int on, int want_mode, long mem)
{
    volatile struct a7c2_state *s = A7C2_STATE;
    uint32_t i, got, gpa;
    unsigned char b, gotb[4], gb = 0, gn;
    int n18 = 0, npair = 0, nhd = 0, rc;
    for (i = 0; i < OG_N; i++) {
        if (hr_rd_fd(mem, OG_PA[i], &b, 1u) != 0) return -1;
        if (b != OG_OLD[i] && b != OG_NEW[i]) return -1;
    }
    if (hr_rd_fd(mem, OG_GOT_SLOT_PA, gotb, 4u) != 0) return -2;
    got = og_le32(gotb);
    if (got < 0x64000000u || got >= 0x65000000u || (got & 3u) != 0u) return -3;
    gpa = got - 0x60000000u + OG_GUARD_OFF;
    if (hr_rd_fd(mem, gpa, &gb, 1u) != 0) return -4;
    if (want_mode == 2) {
        if (og_hd_static(mem, 0) != 0) return -8;
    }
    rc = og_rt_scan(0, (want_mode == 2), mem, &n18, &npair, &nhd);
    if (rc != 0) return -5;
    if (on && n18 <= 0) return -5;

    if (on) {
        gn = (unsigned char)(gb | OG_GUARD_BIT);
        if (gn != gb && hr_wr_fd(mem, gpa, &gn, 1u) != 0) return -6;
        for (i = 0; i < OG_N; i++) {
            if (hr_rd_fd(mem, OG_PA[i], &b, 1u) != 0) goto rollback;
            if (b == OG_NEW[i]) continue;
            if (hr_wr_fd(mem, OG_PA[i], &OG_NEW[i], 1u) != 0) goto rollback;
        }
        if (want_mode == 2) {
            if (og_hd_static(mem, 1) != 0) goto rollback;
        }
        if (og_rt_scan(1, (want_mode == 2), mem, &n18, &npair, &nhd) != 0) goto rollback;
        s->og_guard_pa = gpa;
        s->og_guard_old = (uint32_t)gb;
        s->og_rt_n = (uint32_t)n18;
        s->og_pair_n = (uint32_t)npair;
        s->og_mode = (uint32_t)want_mode;
        return 0;
    } else {
        for (i = 0; i < OG_N; i++) {
            if (hr_rd_fd(mem, OG_PA[i], &b, 1u) != 0) goto rollback;
            if (b == OG_OLD[i]) continue;
            if (hr_wr_fd(mem, OG_PA[i], &OG_OLD[i], 1u) != 0) goto rollback;
        }
        if (want_mode == 2) {
            if (og_hd_static(mem, 2) != 0) goto rollback;
        }
        if (og_rt_scan(2, (want_mode == 2), mem, &n18, &npair, &nhd) != 0) goto rollback;
        if (s->og_guard_pa) {
            unsigned char oldg = (unsigned char)s->og_guard_old;
            (void)hr_wr_fd(mem, (uint32_t)s->og_guard_pa, &oldg, 1u);
            s->og_guard_pa = 0u;
        }
        s->og_hd_n = 0u;
        s->og_hd_pair_n = 0u;
        s->og_mode = 0u;
        return 0;
    }
rollback:
    for (uint32_t j = 0; j < OG_N; j++) {
        unsigned char c;
        if (hr_rd_fd(mem, OG_PA[j], &c, 1u) == 0) {
            if (on && c == OG_NEW[j]) (void)hr_wr_fd(mem, OG_PA[j], &OG_OLD[j], 1u);
            else if (!on && c == OG_OLD[j]) (void)hr_wr_fd(mem, OG_PA[j], &OG_NEW[j], 1u);
        }
    }
    if (on) {
        if (want_mode == 2) (void)og_hd_static(mem, 2);
        (void)og_hd_rt_restore(s, mem);
        (void)og_rt_scan(2, 0, mem, &n18, &npair, &nhd);
        if (gb != gn) (void)hr_wr_fd(mem, gpa, &gb, 1u);
    } else {
        if (want_mode == 2) (void)og_hd_static(mem, 1);
        (void)og_hd_rt_reapply(s, mem);
        (void)og_rt_scan(1, 0, mem, &n18, &npair, &nhd);
    }
    return -7;
}


static int og_apply(int on, int want_mode)
{
    long f = sc3(5, (long)"/dev/mem", 2, 0);
    int rc;
    if (f < 0) return -1;
    rc = og_apply_fd(on, want_mode, f);
    sc3(6, f, 0, 0);
    return rc;
}

/* v30: 电影模式 / 录制中热改 sensor timing 表必重启；开启前必须回到拍照档。
 * getMovieModeStatus() 是“当前是否电影模式”，不是“菜单是否含电影项”的能力标志；
 * 再用 CmnRecUtil::getMovRecSts() 做第二道保险（>0 = 电影模式或录制中）。 */
static int og_is_movie_or_rec(void)
{
    int (*mm)(void) = (void *)MT_MOVIE_MODE;
    int (*rs)(void) = (void *)MT_MOV_REC_STS;
    if (mm && mm() != 0) return 1;
    if (rs && rs() > 0) return 1;
    return 0;
}

static void og_toggle(volatile struct a7c2_state *s, uint32_t now, uint32_t mode)
{
    /* v32：OpenGate 在 A7C 2.00 上只能做运行期热改，会破坏 sensor/ISP/编码器对齐状态
     * 并触发看门狗重启；4K/1080p 两个入口已整体禁用，点击只清状态，不排队任何热改。 */
    (void)now;
    (void)mode;
    s->og_req = 0u;
    s->og_req_mode = 0u;
    s->og_arm_ms = 0u;
    s->og_pend_mode = 0u;
    s->og_err = 0u;
}

/* ---- 列表页渲染：一格 = 名称 + 值 ---- */
/* ---- v5：触屏滑杆（对焦包围页 0..3 行，按 x 坐标 300..630 绝对映射）---- */
/* v31：返回 1 表示数值真的变了（只有变化才触发重绘，拖动时按节流刷新）。*/
static int apply_slider(volatile struct a7c2_state *s, uint32_t r, int x)
{
    int t = x - 300;
    int n, idx = 0, acc;
    uint32_t old = 0u, nv = 0u;
    if (t < 0) t = 0;
    if (t > 330) t = 330;
    n = (r == 0u) ? 6 : ((r == 1u) ? 7 : ((r == 2u) ? 5 : 3));
    acc = t * n;
    while (acc >= 331 && idx < n - 1) { acc -= 331; idx++; }
    if (r == 0u) {
        old = s->bkt_n; nv = (uint32_t)(idx + 1) * 5u; s->bkt_n = nv;
    } else if (r == 1u) {
        old = s->bkt_step; nv = (uint32_t)(idx + 1); s->bkt_step = nv;
    } else if (r == 2u) {
        static const uint32_t opt[5] = {800u, 1200u, 1500u, 2000u, 2500u};
        old = s->bkt_wait; nv = opt[idx]; s->bkt_wait = nv;
    } else if (r == 3u) {
        static const uint32_t opt[3] = {3000u, 5000u, 8000u};
        old = s->bkt_delay; nv = opt[idx]; s->bkt_delay = nv;
    }
    return (nv != old) ? 1 : 0;
}

/* ---- v23：统一的数值状态颜色（ON/开=绿，OFF/关=灰，E* =红，确认/应用中=橙）---- */
static const unsigned char *val_color(const char *v)
{
    if (!v || !v[0]) return C_VAL;
    if (v[0] == 'O' && v[1] == 'N') return C_OK;
    if (v[0] == 'O' && v[1] == 'F') return C_DIM;
    if (v[0] == 'E' && v[1] >= '1' && v[1] <= '8') return C_ERR;
    if ((unsigned char)v[0] == 0xE7 && (unsigned char)v[1] == 0xA6 && (unsigned char)v[2] == 0x81) return C_DIM;  /* v32: 禁用 */
    if ((unsigned char)v[0] == 0xE5 && (unsigned char)v[1] == 0x85 && (unsigned char)v[2] == 0x88) return C_ERR;  /* 先切拍照 */
    if ((unsigned char)v[0] == 0xE5 && (unsigned char)v[1] == 0x85 && (unsigned char)v[2] == 0xB3 &&
        (unsigned char)v[3] == 0xE9 && (unsigned char)v[4] == 0x97 && (unsigned char)v[5] == 0xAD) return C_WARN; /* 关闭中 */
    if ((unsigned char)v[0] == 0xE5 && (unsigned char)v[1] == 0x86 && (unsigned char)v[2] == 0x8D) return C_WARN; /* 再点确认 */
    if ((unsigned char)v[0] == 0xE5 && (unsigned char)v[1] == 0xBA && (unsigned char)v[2] == 0x94) return C_WARN; /* 应用中 */
    if ((unsigned char)v[0] == 0xE5 && (unsigned char)v[1] == 0xBC && (unsigned char)v[2] == 0x80) return C_OK;   /* 开 */
    if ((unsigned char)v[0] == 0xE5 && (unsigned char)v[1] == 0x85 && (unsigned char)v[2] == 0xB3) return C_DIM;  /* 关 */
    return C_VAL;
}

/* ---- v5/v23：快捷 Fn 面板（覆盖第 3 列；6 项快捷动作，左/右滑或点底部按钮开关）---- */
static void ui_hide(volatile struct a7c2_state *s, int rr);
static const char *og_row_val(volatile struct a7c2_state *s, uint32_t mode);
static void draw_fn_overlay(volatile struct a7c2_state *s)
{
    place_panel(s, (void *)s->panels[PNL_COL3_BG], 295, 46, 344, 378);
    style_panel(s, (void *)s->panels[PNL_COL3_BG], C_BLACK, C_SONY_ORANGE, 1.0f);
    label_set_text(s, (void *)s->labels[LBL_TOP_CAT], "快捷 Fn");
    label_set_text(s, (void *)s->labels[LBL_TOP_CNT], "点按执行");
    for (int r = 0; r < 6; r++) {
        int yy = 52 + r * 60;
        int prs = (s->pressed_hit == HIT_ROW_BASE + r);
        int foc = (s->fn_open && (uint32_t)r == s->ui_sel);
        const char *nm;
        const char *val = "";
        if (r == 0) {
            int a = hr_state_4k();
            nm = "超采 4K"; val = (a == 1) ? "ON" : ((a == 0) ? "OFF" : "?");
        } else if (r == 1) {
            int a = hr_state_hd();
            nm = "1080 超采"; val = (a == 1) ? "ON" : ((a == 0) ? "OFF" : "?");
        } else if (r == 2) {
            nm = "OpenGate 4K"; val = og_row_val(s, 1u);
        } else if (r == 3) {
            nm = "OpenGate 1080p"; val = og_row_val(s, 2u);
        } else if (r == 4) {
            nm = "对焦包围 开始";
        } else {
            nm = "返回";
        }
        place_panel(s, (void *)s->panels[PNL_ROW0 + r], 300, yy, 330, 54);
        style_panel(s, (void *)s->panels[PNL_ROW0 + r], prs ? C_ROW_PRESS : (foc ? C_ROW_SEL : C_COL3_BG), C_TRANSPARENT, 0.0f);
        place_label_scaled(s, (void *)s->labels[LBL_ROW_NAME0 + r], 310, yy + 12, 210, 30, 0.78f, 1.282f, C_WHITE);
        label_set_text(s, (void *)s->labels[LBL_ROW_NAME0 + r], nm);
        place_label_scaled(s, (void *)s->labels[LBL_ROW_VAL0 + r], 468, yy + 12, 152, 30, 0.75f, 1.333f,
                           (prs || foc) ? C_WHITE : val_color(val));
        label_set_text(s, (void *)s->labels[LBL_ROW_VAL0 + r], val);
    }
    for (int r = 6; r < (int)A7C2_SET_ROWS; r++) ui_hide(s, r);
}

static void ui_row(volatile struct a7c2_state *s, int rr, const char *nm, const char *val, int em)
{
    int yy = 52 + rr * 60;
    int prs = (s->pressed_hit == HIT_ROW_BASE + rr);
    int foc = (s->focus_col == 2 && (uint32_t)rr == s->ui_sel);
    int sel = ((uint32_t)rr == s->ui_sel);
    (void)em;
    place_panel(s, (void *)s->panels[PNL_ROW0 + rr], 300, yy, 330, 54);
    /* 与原生一致：只有「当前选中行」有底色 */
    style_panel(s, (void *)s->panels[PNL_ROW0 + rr],
                prs ? C_ROW_PRESS : (foc ? C_SONY_ORANGE : (sel ? C_ROW_SEL : C_COL3_BG)),
                C_TRANSPARENT, 0.0f);
    place_label_scaled(s, (void *)s->labels[LBL_ROW_NAME0 + rr], 310, yy + 12, 210, 30, 0.78f, 1.282f, C_WHITE);
    label_set_text(s, (void *)s->labels[LBL_ROW_NAME0 + rr], nm);
    place_label_scaled(s, (void *)s->labels[LBL_ROW_VAL0 + rr], 468, yy + 12, 152, 30, 0.75f, 1.333f,
                       foc ? C_WHITE : (prs ? C_WHITE : val_color(val)));
    label_set_text(s, (void *)s->labels[LBL_ROW_VAL0 + rr], val);
}
static void ui_hide(volatile struct a7c2_state *s, int rr)
{
    place_panel(s, (void *)s->panels[PNL_ROW0 + rr], -400, 0, 1, 1);
    place_label_scaled(s, (void *)s->labels[LBL_ROW_NAME0 + rr], -400, 0, 1, 1, 0.78f, 1.282f, C_DIM);
    place_label_scaled(s, (void *)s->labels[LBL_ROW_VAL0 + rr], -400, 0, 1, 1, 0.75f, 1.333f, C_DIM);
}
/* 插件页的虚拟页列表: 1=插件(原生 mod 行) 3=对焦包围
 * 2026-12-16 v2：把「4=超采」从菜单里摘掉 —— 它的补丁地址是 2.03 av-cam 的，
 * 在 2.00 上写 /dev/mem 会改坏运行中的代码（点了就重启）。等拿到 2.00 固件重新定位后再放回来。 */
#define VPG_N 5u
static const uint32_t VPG_PAGES[5] = {1u, 3u, 4u, 5u, 2u};  /* v23: 恢复「快门音」页（第5项） */
static uint32_t vpg_cycle(uint32_t cur, int dir)
{
    int idx = 0, i;
    for (i = 0; i < (int)VPG_N; i++) if (VPG_PAGES[i] == cur) { idx = i; break; }
    idx += (dir > 0) ? 1 : -1;
    if (idx < 0) idx = (int)VPG_N - 1;
    if (idx >= (int)VPG_N) idx = 0;
    return VPG_PAGES[idx];
}

static const char *og_row_val(volatile struct a7c2_state *s, uint32_t mode)
{
    /* v32：入口固定显示“禁用”，不随 og_req/og_err 变化，避免误以为还能执行。 */
    (void)s;
    (void)mode;
    return "\xe7\xa6\x81\xe7\x94\xa8";
}

static const char *dcv_val_str(volatile struct a7c2_state *s)
{
    switch (s->dcv_err) {
    case 1u: return "E1";
    case 2u: return "E2";
    case 3u: return "E3";
    case 4u: return "E4";
    case 5u: return "E5";
    case 6u: return "E6";
    default: return "E7";
    }
}

static void ui_page(volatile struct a7c2_state *s)
{
    char b[16];
    for (int rr = 0; rr < (int)A7C2_SET_ROWS; rr++) ui_hide(s, rr);
    if (s->vpg == 2u) {
        uint32_t vv = s->sfx_vol; if (vv > 2u) vv = 2u;
        ui_row(s, 0, "\xe5\xbf\xab\xe9\x97\xa8\xe9\x9f\xb3", s->sfx_muted ? "OFF" : "ON", 1);
        ui_row(s, 1, "\xe9\x9f\xb3\xe6\x95\x88", s->sfx_has_sd ? (const char *)s->sfx_name : "\xe5\x86\x85\xe7\xbd\xae", 1);
        ui_row(s, 2, "\xe9\x9f\xb3\xe9\x87\x8f",
               (vv == 0u) ? "\xe4\xbd\x8e" : ((vv == 1u) ? "\xe4\xb8\xad" : "\xe9\xab\x98"), 0);
        ui_row(s, 3, "\xe8\xbf\x94\xe5\x9b\x9e", "", 1);
    } else if (s->vpg == 3u) {
        u_utoa(b, s->bkt_n);          ui_row(s, 0, "\xe5\xbc\xa0\xe6\x95\xb0", b, 0);
        u_utoa(b, s->bkt_step);       ui_row(s, 1, "\xe6\xad\xa5\xe8\xbf\x9b", b, 0);
        u_ms(b, s->bkt_wait);         ui_row(s, 2, "\xe9\x97\xb4\xe9\x9a\x94", b, 0);
        u_sec(b, s->bkt_delay);       ui_row(s, 3, "\xe5\x80\x92\xe8\xae\xa1\xe6\x97\xb6", b, 0);
        ui_row(s, 4, "\xe5\xbc\x80\xe5\xa7\x8b", "", 1);
        ui_row(s, 5, "\xe8\xbf\x94\xe5\x9b\x9e", "", 1);
    } else if (s->vpg == 4u) {
        int a4 = hr_state_4k(), ah = hr_state_hd(), cm = cine_mode();
        uint32_t tv = s->cine_tier & 3u, gv = s->cine_gop;
        const char *mstr = (cm == 0) ? "4K 420" : (cm == 1) ? "4K 422I" : (cm == 2) ? "4K 8b422" : (cm == 3) ? "\xe5\x85\xb3" : "?";
        const char *tstr = (cm == 1 || cm == 2) ? "100M" : ((tv == 0u) ? "100M" : (tv == 1u) ? "150M" : (tv == 2u) ? "200M" : "240M");
        const char *gstr = (gv == 0u) ? "\xe7\x9f\xad\xe6\x97\xa0\x42" : ((gv == 1u) ? "\xe7\x9f\xadGOP" : "\xe5\x8e\x9f\xe5\x8e\x82");
        ui_row(s, 0, "\xe8\xb6\x85\xe9\x87\x87 4K",   a4 == 1 ? "ON" : (a4 == 0 ? "OFF" : "?"), 1);
        ui_row(s, 1, "1080 \xe8\xb6\x85\xe9\x87\x87", ah == 1 ? "ON" : (ah == 0 ? "OFF" : "?"), 1);
        ui_row(s, 2, "Cine 4:2:2", mstr, 1);
        ui_row(s, 3, "Cine \xe7\xa0\x81\xe7\x8e\x87", tstr, 1);
        ui_row(s, 4, "GOP \xe7\xb1\xbb\xe5\x9e\x8b", gstr, 1);
        ui_row(s, 5, "\xe8\xbf\x94\xe5\x9b\x9e", "", 1);
    } else if (s->vpg == 5u) {
        ui_row(s, 0, "\xe5\x8e\xbb\xe6\x8b\x9c\xe8\x80\xb3 50%",
               (s->dcv_on == 1u) ? "ON" : (s->dcv_err ? dcv_val_str(s) : "OFF"), 1);
        ui_row(s, 1, "\xe5\xbd\x95\xe5\x83\x8f\xe9\x99\x8d\xe5\x99\xaa",
               (s->nr_off == 1u) ? "\xe5\x85\xb3" : "\xe6\xa0\x87\xe5\x87\x86", 1);
        ui_row(s, 2, "6K-1080\xe8\xb6\x85\xe9\x87\x87",
               (s->k6_on == 1u) ? "ON" : "OFF", 1);
        ui_row(s, 3, "OpenGate 4K", og_row_val(s, 1u), 1);
        ui_row(s, 4, "OpenGate 1080p", og_row_val(s, 2u), 1);
        ui_row(s, 5, "\xe8\xbf\x94\xe5\x9b\x9e", "", 1);
    }
}

static void bkt_start(volatile struct a7c2_state *s);
static uint32_t bk_next_n(uint32_t n);
static void bk_start(volatile struct a7c2_state *s, uint32_t now);

/* v23：快捷 Fn 面板行动作（触摸抬起与硬件 OK 共用一条路径）。
 * 行 0=4K超采 1=1080超采 2=OpenGate 4K 3=OpenGate 1080p 4=对焦包围开始 5=返回 */
static void fn_act(volatile struct a7c2_state *s, unsigned fr, uint32_t now)
{
    if (fr == 0u) { hr_apply_4k(hr_state_4k() != 1); }
    else if (fr == 1u) { hr_hd_toggle_s(s); }
    else if (fr == 2u) { og_toggle(s, now, 1u); }
    else if (fr == 3u) { og_toggle(s, now, 2u); }
    else if (fr == 4u) { s->fn_open = 0u; bk_start(s, now); return; }
    else { s->fn_open = 0u; return; }
    s->last_mode = 0u;
    s->need_rehide = 1u;
}

/* 页2/页3 的行动作：返回 2 = 要关菜单（对焦包围「开始」） */
static int ui_act(volatile struct a7c2_state *s, uint32_t pg, uint32_t r)
{
    if (pg == 2u) {
        if (r == 0u) sfx_toggle();
        else if (r == 1u) { sfx_cycle(); sfx_reload_now(); }
        else if (r == 2u) { int v = sfx_get_vol(); sfx_set_vol(v >= 2 ? 0 : v + 1); }
        else if (r == 3u) s->vpg = 1u;
        return 1;
    }
    if (pg == 3u) {
        if (r == 0u) { s->bkt_n = bk_next_n(s->bkt_n); }
        else if (r == 1u) { s->bkt_step++; if (s->bkt_step > 7u) s->bkt_step = 1u; }
        else if (r == 2u) {
            if (s->bkt_wait >= 2500u) s->bkt_wait = 800u;
            else if (s->bkt_wait == 800u) s->bkt_wait = 1200u;
            else if (s->bkt_wait == 1200u) s->bkt_wait = 1500u;
            else if (s->bkt_wait == 1500u) s->bkt_wait = 2000u;
            else s->bkt_wait = 2500u;
        } else if (r == 3u) {
            if (s->bkt_delay >= 8000u) s->bkt_delay = 3000u;
            else if (s->bkt_delay == 3000u) s->bkt_delay = 5000u;
            else s->bkt_delay = 8000u;
        } else if (r == 4u) {
            bk_start(s, now_ms());   /* 菜单内执行；拍完自己关菜单 */
            return 1;
        } else if (r == 5u) s->vpg = 1u;
        return 1;
    }
    if (pg == 4u) {
        if (r == 0u) hr_apply_4k(hr_state_4k() != 1);
        else if (r == 1u) hr_hd_toggle_s(s);
        else if (r == 2u) cine_cycle_mode(s);
        else if (r == 3u) cine_cycle_tier(s);
        else if (r == 4u) cine_cycle_gop(s);
        else if (r == 5u) s->vpg = 1u;
        return 1;
    }
    if (pg == 5u) {
        if (r == 0u) dcv_toggle(s);
        else if (r == 1u) nr_toggle(s);
        else if (r == 2u) k6_toggle(s);
        else if (r == 3u) og_toggle(s, now_ms(), 1u);
        else if (r == 4u) og_toggle(s, now_ms(), 2u);
        else if (r == 5u) s->vpg = 1u;
        return 1;
    }
    return 0;
}

/* 插件页按键：返回 2=关菜单 / 1=已处理需重绘 / 0=交回原生 / -1=已吃掉 */
static int ui_keys(volatile struct a7c2_state *s, int32_t ph, int32_t pv, uint32_t pok)
{
    a7c2_trace_ev(s, "UIN", ((uint32_t)(ph & 0xf) << 20) | ((uint32_t)(pv & 0xf) << 16)
                            | ((s->vpg & 0xf) << 12) | ((pok & 0xf) << 8) | (s->focus_col & 0xf));
    /* v23：快捷 Fn 面板打开时，硬件方向/OK 优先操作面板而不是背后的页面 */
    if (s->fn_open) {
        if (pv != 0) {
            int ns = (int)s->ui_sel + (int)pv;
            while (ns < 0) ns += 6;
            while (ns >= 6) ns -= 6;
            s->ui_sel = (uint32_t)ns;
            return 1;
        }
        if (ph < 0) { s->fn_open = 0u; return 1; }
        if (ph > 0) { s->fn_open = 0u; return 1; }
        if (pok) {
            unsigned fr = s->ui_sel;
            if (fr > 5u) fr = 5u;
            fn_act(s, fr, now_ms());
            return 1;
        }
        return 0;   /* 无硬件输入：不触发重绘 */
    }
    if (s->shown_vpg >= 2u && s->shown_vpg <= 5u &&
        (s->vpg < 2u || s->vpg > 5u)) s->vpg = s->shown_vpg;
    if (ph < 0) { if (s->focus_col > 0) s->focus_col--; }
    else if (ph > 0) { if (s->focus_col < 2) s->focus_col++; }

    if (s->vpg >= 2u) {
        uint32_t nrows = (s->vpg == 2u) ? 4u : 6u;
        if (pv != 0) {
            if (s->focus_col == 0) return 0;        /* 分类栏：交回原生切分类 */
            if (s->focus_col == 1) {
                s->vpg = vpg_cycle(s->vpg, (int)pv);
                s->ui_sel = 0u;
            } else {
                int ns = (int)s->ui_sel + (int)pv;
                if (ns < 0) ns = (int)nrows - 1;
                if (ns >= (int)nrows) ns = 0;
                s->ui_sel = (uint32_t)ns;
            }
        }
        if (pok) {
            if (s->focus_col < 2) {
                s->focus_col++;
            } else {
                int rc = ui_act(s, s->vpg, s->ui_sel);
                if (rc == 2) return 2;
                if (s->vpg == 2u) sfx_refresh(s);
            }
        }
        return 1;
    }

    /* 页 1：页列/分类栏的上下用来切页，内容列交回原生（那些是真实的 mod 行）*/
    if (pv != 0 && s->focus_col == 1) {
        s->vpg = vpg_cycle(s->vpg, (int)pv);
        s->ui_sel = 0u;
        return 1;
    }
    if (pok && s->focus_col <= 1) { s->focus_col = 2; return 1; }
    if (ph > 0) return 1;          /* 已在最右列：吃掉，别让原生当 OK 用（会退出菜单）*/
    if (ph < 0) return 1;
    return 0;
}

/* 对焦包围起拍：写参数文件，然后关掉菜单（菜单开着相机不吃快门/对焦事件）*/
static void bkt_start(volatile struct a7c2_state *s)
{
    char b[32];
    int n = 0;
    n += u_utoa(b + n, s->bkt_n);      b[n++] = ',';
    n += u_utoa(b + n, s->bkt_step);   b[n++] = ',';
    n += u_utoa(b + n, 900u);          b[n++] = ',';
    n += u_utoa(b + n, 1500u);         b[n++] = ',';
    n += u_utoa(b + n, s->bkt_delay);
    {
        long fd = sc3(5, (long)"/tmp/jiritsu/bkt", SFX_WR, SFX_MODE);
        if (fd >= 0) { sc3(4, fd, (long)b, (long)n); sc3(6, fd, 0, 0); }
    }
    a7c2_trace_ev(s, "BKT", (unsigned)n);
}


/* 原生行绘制（第 1 页 / 普通页共用），抽出来给插件页复用 */
static void draw_native_rows(volatile struct a7c2_state *s, uint32_t menu,
                            uint32_t rows, uint32_t row_sel, int fcol)
{
    for (uint32_t r = 0; r < A7C2_SET_ROWS; r++) {
        int y = 52 + (int)r * 60;
        if (r < rows) {
            int is_act = (r + 1u == row_sel);
            int is_foc = (is_act && fcol == 2);
            int is_prs = (s->pressed_hit == HIT_ROW_BASE + (int)r);
            const unsigned char *bg = is_prs ? C_ROW_PRESS : (is_foc ? C_SONY_ORANGE : (is_act ? C_ROW_SEL : C_COL3_BG));
            uint32_t btn = menu + 0x9350u + r * 0x1118u;

            place_panel(s, (void *)s->panels[PNL_ROW0 + r], 300, y, 330, 54);
            style_panel(s, (void *)s->panels[PNL_ROW0 + r], bg, C_TRANSPARENT, 0.0f);

            place_label_scaled(s, (void *)s->labels[LBL_ROW_NAME0 + r], 310, y + 12, 206, 30,
                               0.78f, 1.282f, C_WHITE);
            set_label_from_src(s, LBL_ROW_NAME0 + r, (void *)s->labels[LBL_ROW_NAME0 + r], (void *)(btn + 0x7c8u));

            place_label_scaled(s, (void *)s->labels[LBL_ROW_VAL0 + r], 518, y + 12, 106, 30,
                               0.75f, 1.333f, is_foc ? C_WHITE : C_VAL);
            set_label_from_src(s, LBL_ROW_VAL0 + r, (void *)s->labels[LBL_ROW_VAL0 + r], (void *)(btn + 0xb60u));
        } else {
            place_panel(s, (void *)s->panels[PNL_ROW0 + r], -400, 0, 1, 1);
            place_label_scaled(s, (void *)s->labels[LBL_ROW_NAME0 + r], -400, 0, 1, 1, 0.78f, 1.282f, C_DIM);
            place_label_scaled(s, (void *)s->labels[LBL_ROW_VAL0 + r], -400, 0, 1, 1, 0.75f, 1.333f, C_DIM);
        }
    }
}

/* ---- Render Pixel-Matched 1:1 Sony A7 IV / A7C II Menu (Photo 2!) ---- */
__attribute__((noinline))
static void a7c2_draw(volatile struct a7c2_state *s, uint32_t mode, uint32_t menu, uint32_t root,
                      uint32_t tab_sel, uint32_t page_sel, uint32_t pages,
                      uint32_t row_sel, uint32_t rows) {
    a7c2_trace(s, "DRAW", (mode << 24) | (tab_sel << 16) | (pages << 8) | rows);
    uint32_t tabs = rd32(root, 8u);
    if (tabs > A7C2_MAX_TABS) tabs = A7C2_MAX_TABS;
    if (tab_sel != 7u) s->shown_vpg = 0u;
    uint32_t r_sel = tab_to_rail(tab_sel);
    const unsigned char *acc = C_RAIL_BRIGHT[r_sel];
    int in_pop = (mode == 2u);
    if (in_pop) s->fn_open = 0;   /* v23: 弹窗期间一律收起快捷 Fn，防止焦点残留 */
    int fcol = in_pop ? 3 : (int)s->focus_col;

    /* Pure Pitch-Black Shell + Matte Dark Col 2 & Col 3 (widened Col 1 for effortless thumb touch!) */
    place_panel(s, (void *)s->panels[PNL_BG], 0, 0, 640, 480);
    style_panel(s, (void *)s->panels[PNL_BG], C_BLACK, C_TRANSPARENT, 0.0f);
    place_panel(s, (void *)s->panels[PNL_COL2_BG], 90, 46, 204, 376);
    style_panel(s, (void *)s->panels[PNL_COL2_BG], C_COL2_BG, C_TRANSPARENT, 0.0f);
    place_panel(s, (void *)s->panels[PNL_COL3_BG], 295, 46, 339, 376);
    style_panel(s, (void *)s->panels[PNL_COL3_BG], C_COL3_BG, C_TRANSPARENT, 0.0f);
    place_panel(s, (void *)s->panels[PNL_DIV23], 294, 46, 1, 376);
    style_panel(s, (void *)s->panels[PNL_DIV23], C_DIV, C_TRANSPARENT, 0.0f);

    /* ---- Top Bar (Pure Black: Category Title left, Page X/Y right) ---- */
    place_label_scaled(s, (void *)s->labels[LBL_TOP_CAT], 12, 8, 360, 32, 0.88f, 1.136f, C_WHITE);
    if (in_pop) {
        uint32_t cur_btn = menu + 0x9350u + (row_sel > 0u ? (row_sel - 1u) : 0u) * 0x1118u;
        set_label_from_src(s, LBL_TOP_CAT, (void *)s->labels[LBL_TOP_CAT], (void *)(cur_btn + 0x7c8u));
    } else {
        label_set_text(s, (void *)s->labels[LBL_TOP_CAT], RAIL_TITLES[r_sel]);
        if (tab_sel == 7u && s->vpg >= 2u && s->vpg <= 5u) {
            int q = 0, z = 0;
            static const char pre[] = "\xe6\x8f\x92\xe4\xbb\xb6 \xe2\x96\xb8 ";
            while (pre[q] && q < 30) { s->ui_title[q] = pre[q]; q++; }
            if (s->vpg == 2u) {
                static const char sg[] = "\xe5\xbf\xab\xe9\x97\xa8\xe9\x9f\xb3";
                while (sg[z] && q < 38) s->ui_title[q++] = sg[z++];
            } else if (s->vpg == 3u) {
                static const char sg[] = "\xe5\xaf\xb9\xe7\x84\xa6\xe5\x8c\x85\xe5\x9b\xb4";
                while (sg[z] && q < 38) s->ui_title[q++] = sg[z++];
            } else if (s->vpg == 4u) {
                static const char sg[] = "\xe8\xb6\x85\xe9\x87\x87";
                while (sg[z] && q < 38) s->ui_title[q++] = sg[z++];
            } else {
                static const char sg[] = "Cine\xe6\x89\xa9\xe5\xb1\x95";
                while (sg[z] && q < 38) s->ui_title[q++] = sg[z++];
            }
            s->ui_title[q] = 0;
            label_set_text(s, (void *)s->labels[LBL_TOP_CAT], s->ui_title);
        }
    }

    char *cnt = (char *)s->top_cnt;
    int cp = uint_append(cnt, 0, 16, page_sel, 0);
    cp = str_append(cnt, cp, 16, "/");
    uint_append(cnt, cp, 16, pages, 0);
    place_label_scaled(s, (void *)s->labels[LBL_TOP_CNT], 500, 8, 128, 32, 0.88f, 1.136f, C_WHITE);
    label_set_text(s, (void *)s->labels[LBL_TOP_CNT], cnt);

    /* ---- Bottom Bar (Authentic Sony A7 IV / A7C II: [Classic / < Back] | [MENU Close]) ---- */
    place_panel(s, (void *)s->panels[PNL_BTN_CLASSIC], 12, 434, 114, 34);
    style_panel(s, (void *)s->panels[PNL_BTN_CLASSIC],
                s->pressed_hit == HIT_BTN_CLASSIC ? C_ROW_PRESS : C_BLACK, C_BTN_EDGE, 1.0f);
    place_label_scaled(s, (void *)s->labels[LBL_BOT_CLASSIC], 14, 437, 110, 28, 0.76f, 1.316f, C_SOFT);
    label_set_text(s, (void *)s->labels[LBL_BOT_CLASSIC], in_pop ? "< \u8fd4\u56de" : "\u539f\u751f\u83dc\u5355");

    place_panel(s, (void *)s->panels[PNL_BTN_CLOSE], 484, 434, 144, 34);
    style_panel(s, (void *)s->panels[PNL_BTN_CLOSE],
                s->pressed_hit == HIT_BTN_CLOSE ? C_ROW_PRESS : C_BLACK, C_BTN_EDGE, 1.0f);
    place_label_scaled(s, (void *)s->labels[LBL_BOT_CLOSE], 486, 437, 140, 28, 0.78f, 1.282f, C_WHITE);
    label_set_text(s, (void *)s->labels[LBL_BOT_CLOSE], "\u5173\u95ed\u83dc\u5355");

    /* v23：底部中间快捷 Fn 按钮（兼提示条，填满原来 141..479 的死区） */
    if (!in_pop) {
        int fn_prs = (s->pressed_hit == HIT_BTN_FN);
        int show_notice = (s->notice_until != 0u && (int32_t)((s->frame_now_ms ? s->frame_now_ms : now_ms()) - s->notice_until) < 0);
        place_panel(s, (void *)s->panels[PNL_BTN_FN], 142, 434, 326, 34);
        style_panel(s, (void *)s->panels[PNL_BTN_FN],
                    fn_prs ? C_ROW_PRESS : (s->fn_open ? C_ROW_SEL : C_COL2_BG),
                    (s->fn_open || show_notice) ? C_SONY_ORANGE : C_BTN_EDGE, 1.0f);
        if (show_notice) {
            place_label_scaled(s, (void *)s->labels[LBL_BOT_FN], 142, 438, 326, 26, 0.70f, 1.428f, C_WARN);
            label_set_text(s, (void *)s->labels[LBL_BOT_FN], "\u6b64\u9879\u9700\u539f\u751f\u83dc\u5355\uff08\u5de6\u4e0b\uff09");
        } else {
            place_label_scaled(s, (void *)s->labels[LBL_BOT_FN], 142, 437, 326, 28, 0.76f, 1.316f,
                               s->fn_open ? C_SONY_ORANGE : C_SOFT);
            label_set_text(s, (void *)s->labels[LBL_BOT_FN],
                s->fn_open ? "\u5173\u95ed Fn \u9762\u677f" : "\u5feb\u6377 Fn \u00b7 \u70b9\u6309\u6216\u53f3\u4fa7\u6a2a\u6ed1");
        }
    } else {
        place_panel(s, (void *)s->panels[PNL_BTN_FN], -300, 0, 1, 1);
        place_label_scaled(s, (void *)s->labels[LBL_BOT_FN], -300, 0, 1, 1, 0.76f, 1.316f, C_DIM);
    }

    /* ---- Column 1: Widened Colored Square Sony Category Icon Blocks (x=10..86, y=46..420) ---- */
    for (uint32_t i = 0; i < A7C2_MAX_TABS; i++) {
        int y = 46 + (int)i * 53;
        int is_act = (i == r_sel);
        int is_foc = (is_act && fcol == 0);
        int is_prs = (s->pressed_hit == HIT_TAB_BASE + (int)i);
        if (RAIL_TO_TAB[i] <= tabs) {
            const unsigned char *bg = is_prs ? C_ROW_PRESS : (is_foc ? C_SONY_ORANGE : (is_act ? C_RAIL_BRIGHT[i] : C_RAIL_IDLE[i]));
            place_panel(s, (void *)s->panels[PNL_TAB0 + i], 10, y, 76, 52);
            style_panel(s, (void *)s->panels[PNL_TAB0 + i], bg, is_foc ? C_WHITE : C_TRANSPARENT, is_foc ? 1.0f : 0.0f);
            draw_rail_icon(s, i, y, bg);
        } else {
            place_panel(s, (void *)s->panels[PNL_TAB0 + i], -100, 0, 1, 1);
            for (uint32_t k = 0; k < A7C2_ICON_PRIMS; k++) place_panel(s, (void *)s->panels[PNL_ICON0 + i * A7C2_ICON_PRIMS + k], -100, 0, 1, 1);
        }
    }

    /* ---- Column 2: Colored Numbered Badges [1]..[14] + Real Group Names + Sony Orange Focus ---- */
    for (int r = 0; r < A7C2_PAGE_ROWS; r++) {
        int pidx = s->page_scroll + r;
        int y = 50 + r * 52;
        if (pidx >= 0 && (uint32_t)pidx < pages) {
            int is_act = ((uint32_t)pidx + 1u == page_sel);
            int is_foc = (is_act && fcol == 1);
            int is_prs = (!in_pop && s->pressed_hit == HIT_PAGE_BASE + r);
            const unsigned char *bg = is_prs ? C_ROW_PRESS : (is_foc ? C_SONY_ORANGE : (is_act ? C_ROW_SEL : C_COL2_BG));

            place_panel(s, (void *)s->panels[PNL_PAGE0 + r], 94, y, 196, 48);
            style_panel(s, (void *)s->panels[PNL_PAGE0 + r], bg, C_TRANSPARENT, 0.0f);

            /* Colored numbered square badge [1], [2], [3]... (Photo 2 exact!) */
            place_panel(s, (void *)s->panels[PNL_PBADGE0 + r], 99, y + 10, 24, 28);
            style_panel(s, (void *)s->panels[PNL_PBADGE0 + r], acc, C_TRANSPARENT, 0.0f);

            char *nt = (char *)s->pnum_txt[r];
            uint_append(nt, 0, 4, (uint32_t)pidx + 1u, 0);
            place_label_scaled(s, (void *)s->labels[LBL_PNUM0 + r], 99, y + 10, 24, 28, 0.72f, 1.389f, C_WHITE);
            label_set_text(s, (void *)s->labels[LBL_PNUM0 + r], nt);

            const char *gname = get_real_group_name(tab_sel, (uint32_t)pidx, (char *)s->page_fb[r]);
            place_label_scaled(s, (void *)s->labels[LBL_PAGE0 + r], 128, y + 10, 160, 28,
                               0.75f, 1.333f, is_act ? C_WHITE : (in_pop ? C_DIM : C_SOFT));
            label_set_text(s, (void *)s->labels[LBL_PAGE0 + r], gname);
        } else {
            place_panel(s, (void *)s->panels[PNL_PAGE0 + r], -200, 0, 1, 1);
            place_panel(s, (void *)s->panels[PNL_PBADGE0 + r], -200, 0, 1, 1);
            place_label_scaled(s, (void *)s->labels[LBL_PNUM0 + r], -200, 0, 1, 1, 0.72f, 1.389f, C_DIM);
            place_label_scaled(s, (void *)s->labels[LBL_PAGE0 + r], -200, 0, 1, 1, 0.75f, 1.333f, C_DIM);
        }
    }

    /* Small white scroll-more bar at bottom of Col 2 if more pages below */
    if ((uint32_t)(s->page_scroll + A7C2_PAGE_ROWS) < pages) {
        place_panel(s, (void *)s->panels[PNL_MORE_DOWN], 180, 417, 24, 4);
        style_panel(s, (void *)s->panels[PNL_MORE_DOWN], C_WHITE, C_TRANSPARENT, 0.0f);
    } else {
        place_panel(s, (void *)s->panels[PNL_MORE_DOWN], -50, 0, 1, 1);
    }

    /* ---- Column 3: Settings List OR In-Place Option Drawer (Solid Sony Orange Focus!) ---- */
    if (in_pop) {
        uint32_t popup = menu + 0xfb20u;
        int (*popup_get_count)(uint32_t) = (void *)MT_POPUP_GET_COUNT;
        int total_i = popup_get_count(popup);
        unsigned total = (total_i > 0) ? (unsigned)total_i : 0u;
        unsigned vis_cnt = rd8(popup, 0x6480u);
        unsigned top = rd8(popup, 0x648cu);
        unsigned sel = rd8(popup, 0x648du);
        if (vis_cnt > A7C2_SET_ROWS) vis_cnt = A7C2_SET_ROWS;

        for (unsigned r = 0; r < A7C2_SET_ROWS; r++) {
            int y = 52 + (int)r * 60;
            if (r < vis_cnt && top + r < total) {
                int is_act = (r == sel);
                int is_prs = (s->pressed_hit == HIT_ROW_BASE + (int)r);
                const unsigned char *bg = is_prs ? C_ROW_PRESS : (is_act ? C_SONY_ORANGE : C_COL3_BG);
                place_panel(s, (void *)s->panels[PNL_ROW0 + r], 300, y, 330, 54);
                style_panel(s, (void *)s->panels[PNL_ROW0 + r], bg, C_TRANSPARENT, 0.0f);

                place_label_scaled(s, (void *)s->labels[LBL_ROW_NAME0 + r], 312, y + 12, 262, 30,
                                   0.82f, 1.220f, C_WHITE);
                set_label_from_src(s, LBL_ROW_NAME0 + r, (void *)s->labels[LBL_ROW_NAME0 + r], (void *)(popup + 0x1070u + r * 0x398u));

                place_label_scaled(s, (void *)s->labels[LBL_ROW_VAL0 + r], 578, y + 12, 44, 30,
                                   0.78f, 1.282f, C_WHITE);
                label_set_text(s, (void *)s->labels[LBL_ROW_VAL0 + r], is_act ? "OK" : "");
            } else {
                place_panel(s, (void *)s->panels[PNL_ROW0 + r], -400, 0, 1, 1);
                place_label_scaled(s, (void *)s->labels[LBL_ROW_NAME0 + r], -400, 0, 1, 1, 0.82f, 1.22f, C_DIM);
                place_label_scaled(s, (void *)s->labels[LBL_ROW_VAL0 + r], -400, 0, 1, 1, 0.78f, 1.28f, C_DIM);
            }
        }
        a7c2_after_draw(s, menu);
        return;
    }

    /* ---- 插件页：虚拟多页（1 插件 / 2 快门音 / 3 对焦包围）----
     * 原生只给了 1 页，这里自己画页列 + 页内容，全部本地处理，不碰原生节点。*/
    if (tab_sel == 7u) {
        uint32_t pg = s->vpg;
        if (pg < 2u || pg > 5u) pg = 1u;
        s->shown_vpg = pg;   /* v22：记录这一帧真正画出来的虚拟页，触摸/按键以它为准 */
        for (int r = 0; r < (int)A7C2_PAGE_ROWS; r++) {
            if (r < (int)VPG_N) {
                int yy = 50 + r * 52;
                int act = (VPG_PAGES[r] == pg);
                const char *gname = (r == 0) ? "\xe6\x8f\x92\xe4\xbb\xb6"
                                   : (r == 1) ? "\xe5\xaf\xb9\xe7\x84\xa6\xe5\x8c\x85\xe5\x9b\xb4"
                                   : (r == 2) ? "\xe8\xb6\x85\xe9\x87\x87"
                                   : (r == 3) ? "Cine\xe6\x89\xa9\xe5\xb1\x95"
                                              : "\xe5\xbf\xab\xe9\x97\xa8\xe9\x9f\xb3";
                place_panel(s, (void *)s->panels[PNL_PAGE0 + r], 94, yy, 196, 48);
                style_panel(s, (void *)s->panels[PNL_PAGE0 + r],
                            act ? (s->focus_col == 1 ? C_SONY_ORANGE : C_ROW_SEL) : C_COL2_BG,
                            act ? C_WHITE : C_TRANSPARENT, act ? 1.0f : 0.0f);
                place_panel(s, (void *)s->panels[PNL_PBADGE0 + r], 99, yy + 10, 24, 28);
                style_panel(s, (void *)s->panels[PNL_PBADGE0 + r], acc, C_TRANSPARENT, 0.0f);
                {
                    char *nt = (char *)s->pnum_txt[r];
                    uint_append(nt, 0, 4, (uint32_t)(r + 1), 0);
                    place_label_scaled(s, (void *)s->labels[LBL_PNUM0 + r], 99, yy + 10, 24, 28, 0.72f, 1.389f, C_WHITE);
                    label_set_text(s, (void *)s->labels[LBL_PNUM0 + r], nt);
                }
                place_label_scaled(s, (void *)s->labels[LBL_PAGE0 + r], 128, yy + 10, 160, 28, 0.75f, 1.333f,
                                   act ? C_WHITE : C_SOFT);
                label_set_text(s, (void *)s->labels[LBL_PAGE0 + r], gname);
            } else {
                place_panel(s, (void *)s->panels[PNL_PAGE0 + r], -200, 0, 1, 1);
                place_panel(s, (void *)s->panels[PNL_PBADGE0 + r], -200, 0, 1, 1);
                place_label_scaled(s, (void *)s->labels[LBL_PNUM0 + r], -200, 0, 1, 1, 0.72f, 1.389f, C_DIM);
                place_label_scaled(s, (void *)s->labels[LBL_PAGE0 + r], -200, 0, 1, 1, 0.75f, 1.333f, C_DIM);
            }
        }
        {
            char *cnt = (char *)s->top_cnt;
            uint32_t pno = 1u;
            for (uint32_t vi = 0; vi < VPG_N; vi++) if (VPG_PAGES[vi] == pg) { pno = vi + 1u; break; }
            int cp = uint_append(cnt, 0, 16, pno, 0);
            cp = str_append(cnt, cp, 16, "/5");
            label_set_text(s, (void *)s->labels[LBL_TOP_CNT], cnt);
        }
        if (pg >= 2u) {
            ui_page(s);
            if (s->fn_open) draw_fn_overlay(s);
            a7c2_after_draw(s, menu);
            return;
        }
        /* pg == 1：显示现有 mod 行（原生数据） */
        draw_native_rows(s, menu, rows, row_sel, fcol);
        if (s->fn_open) draw_fn_overlay(s);
        a7c2_after_draw(s, menu);
        return;
    }

    for (uint32_t r = 0; r < A7C2_SET_ROWS; r++) {
        int y = 52 + (int)r * 60;
        if (r < rows) {
            int is_act = (r + 1u == row_sel);
            int is_foc = (is_act && fcol == 2);
            int is_prs = (s->pressed_hit == HIT_ROW_BASE + (int)r);
            const unsigned char *bg = is_prs ? C_ROW_PRESS : (is_foc ? C_SONY_ORANGE : (is_act ? C_ROW_SEL : C_COL3_BG));
            uint32_t btn = menu + 0x9350u + r * 0x1118u;

            place_panel(s, (void *)s->panels[PNL_ROW0 + r], 300, y, 330, 54);
            style_panel(s, (void *)s->panels[PNL_ROW0 + r], bg, C_TRANSPARENT, 0.0f);

            place_label_scaled(s, (void *)s->labels[LBL_ROW_NAME0 + r], 310, y + 12, 206, 30,
                               0.78f, 1.282f, C_WHITE);
            set_label_from_src(s, LBL_ROW_NAME0 + r, (void *)s->labels[LBL_ROW_NAME0 + r], (void *)(btn + 0x7c8u));

            place_label_scaled(s, (void *)s->labels[LBL_ROW_VAL0 + r], 518, y + 12, 106, 30,
                               0.75f, 1.333f, is_foc ? C_WHITE : C_VAL);
            set_label_from_src(s, LBL_ROW_VAL0 + r, (void *)s->labels[LBL_ROW_VAL0 + r], (void *)(btn + 0xb60u));
        } else {
            place_panel(s, (void *)s->panels[PNL_ROW0 + r], -400, 0, 1, 1);
            place_label_scaled(s, (void *)s->labels[LBL_ROW_NAME0 + r], -400, 0, 1, 1, 0.78f, 1.282f, C_DIM);
            place_label_scaled(s, (void *)s->labels[LBL_ROW_VAL0 + r], -400, 0, 1, 1, 0.75f, 1.333f, C_DIM);
        }
    }
    /* v23：非插件页也真正把快捷 Fn 面板画出来（以前只在 tab7 调用，横滑后在别页形成不可见 Fn 态吞点击） */
    if (s->fn_open) draw_fn_overlay(s);
    a7c2_after_draw(s, menu);
}

/* ---- v25：原生二级/多级页面 → 新菜单全宽二级页 ---- */
static void a7c2_confirm_popup_option(volatile struct a7c2_state *s, uint32_t menu, unsigned r);
static void a7c2_set_visible(volatile struct a7c2_state *s, uint32_t menu, int vis);

static int a7c2_hit_sub(int x, int y) {
    if (x >= 0 && x <= 140 && y >= 426 && y <= 479) return HIT_BTN_CLASSIC;
    if (x >= 141 && x <= 479 && y >= 426 && y <= 479) return HIT_BTN_FN;
    if (x >= 480 && x <= 639 && y >= 426 && y <= 479) return HIT_BTN_CLOSE;
    if (x >= 95 && x <= 639 && y >= 44 && y <= 425) {
        int dy = y - 52;
        if (dy < 0) dy = 0;
        int idx = 0;
        while (dy >= 60 && idx < A7C2_SET_ROWS - 1) { dy -= 60; idx++; }
        return HIT_ROW_BASE + idx;
    }
    return HIT_NONE;
}

static void a7c2_draw_sub(volatile struct a7c2_state *s, uint32_t mode, uint32_t menu, uint32_t now)
{
    (void)now;
    uint32_t tab_sel = s->last_tab;
    if (tab_sel < 1u || tab_sel > 7u) tab_sel = 1u;
    uint32_t r_sel = tab_to_rail(tab_sel);
    if (r_sel >= A7C2_MAX_TABS) r_sel = 0u;
    const unsigned char *acc = C_RAIL_BRIGHT[r_sel];
    int in_pop = (mode == 2u);

    place_panel(s, (void *)s->panels[PNL_BG], 0, 0, 640, 480);
    style_panel(s, (void *)s->panels[PNL_BG], C_BLACK, C_TRANSPARENT, 0.0f);
    place_panel(s, (void *)s->panels[PNL_COL2_BG], 90, 46, 544, 376);
    style_panel(s, (void *)s->panels[PNL_COL2_BG], C_COL2_BG, C_TRANSPARENT, 0.0f);
    place_panel(s, (void *)s->panels[PNL_COL3_BG], -300, 0, 1, 1);
    place_panel(s, (void *)s->panels[PNL_DIV23], -300, 0, 1, 1);

    /* 顶部标题：当前层级名称（行名称资源）+ 右上角 选中/总数 */
    place_label_scaled(s, (void *)s->labels[LBL_TOP_CAT], 12, 8, 420, 32, 0.88f, 1.136f, C_WHITE);
    {
        uint32_t rid = 0u;
        if (in_pop) rid = s->sub_pop_title_rid;
        else if (s->sub_depth >= 1u && s->sub_depth <= 4u) rid = s->sub_title_stack[s->sub_depth - 1u];
        if (rid != 0u && rid != 0xffffffffu) set_label_rid(s, (void *)s->labels[LBL_TOP_CAT], rid);
        else label_set_text(s, (void *)s->labels[LBL_TOP_CAT], "\xe5\xad\x90\xe8\x8f\x9c\xe5\x8d\x95"); /* 子菜单 */
    }

    uint32_t rows = 0u, row_sel = 1u;
    if (in_pop) {
        uint32_t popup = menu + 0xfb20u;
        int (*popup_get_count)(uint32_t) = (void *)MT_POPUP_GET_COUNT;
        int ti = popup_get_count(popup);
        unsigned vis = rd8(popup, 0x6480u);
        unsigned sel = rd8(popup, 0x648du);
        rows = (ti > 0) ? (uint32_t)ti : 0u;
        if (vis > A7C2_SET_ROWS) vis = A7C2_SET_ROWS;
        row_sel = (uint32_t)sel + 1u;
        char *cnt = (char *)s->top_cnt;
        int cp = uint_append(cnt, 0, 16, row_sel, 0);
        cp = str_append(cnt, cp, 16, "/");
        (void)uint_append(cnt, cp, 16, rows, 0);
        rows = vis;
        place_label_scaled(s, (void *)s->labels[LBL_TOP_CNT], 500, 8, 128, 32, 0.88f, 1.136f, C_WHITE);
        label_set_text(s, (void *)s->labels[LBL_TOP_CNT], cnt);
    } else {
        if (s->sub_node) {
            rows = rd32(s->sub_node, 8u);
            if (rows > A7C2_SET_ROWS) rows = A7C2_SET_ROWS;
            unsigned si = 0u;
            if (((int (*)(uint32_t, unsigned *))(MT_NODE_SEL_INDEX))(s->sub_node, &si) == 1 &&
                si >= 1u && si <= rows) row_sel = si;
            else row_sel = 1u;
        }
        char *cnt = (char *)s->top_cnt;
        int cp = uint_append(cnt, 0, 16, row_sel, 0);
        cp = str_append(cnt, cp, 16, "/");
        (void)uint_append(cnt, cp, 16, rows, 0);
        place_label_scaled(s, (void *)s->labels[LBL_TOP_CNT], 500, 8, 128, 32, 0.88f, 1.136f, C_WHITE);
        label_set_text(s, (void *)s->labels[LBL_TOP_CNT], cnt);
    }

    /* 底栏 */
    place_panel(s, (void *)s->panels[PNL_BTN_CLASSIC], 12, 434, 114, 34);
    style_panel(s, (void *)s->panels[PNL_BTN_CLASSIC],
                s->pressed_hit == HIT_BTN_CLASSIC ? C_ROW_PRESS : C_BLACK, C_BTN_EDGE, 1.0f);
    place_label_scaled(s, (void *)s->labels[LBL_BOT_CLASSIC], 14, 437, 110, 28, 0.76f, 1.316f, C_SOFT);
    label_set_text(s, (void *)s->labels[LBL_BOT_CLASSIC], "< \xe8\xbf\x94\xe5\x9b\x9e"); /* < 返回 */

    place_panel(s, (void *)s->panels[PNL_BTN_CLOSE], 484, 434, 144, 34);
    style_panel(s, (void *)s->panels[PNL_BTN_CLOSE],
                s->pressed_hit == HIT_BTN_CLOSE ? C_ROW_PRESS : C_BLACK, C_BTN_EDGE, 1.0f);
    place_label_scaled(s, (void *)s->labels[LBL_BOT_CLOSE], 486, 437, 140, 28, 0.78f, 1.282f, C_WHITE);
    label_set_text(s, (void *)s->labels[LBL_BOT_CLOSE], "\xe5\x85\xb3\xe9\x97\xad\xe8\x8f\x9c\xe5\x8d\x95"); /* 关闭菜单 */

    if (!in_pop) {
        place_panel(s, (void *)s->panels[PNL_BTN_FN], 142, 434, 326, 34);
        style_panel(s, (void *)s->panels[PNL_BTN_FN],
                    s->pressed_hit == HIT_BTN_FN ? C_ROW_PRESS : (s->fn_open ? C_ROW_SEL : C_COL2_BG),
                    s->fn_open ? C_SONY_ORANGE : C_BTN_EDGE, 1.0f);
        place_label_scaled(s, (void *)s->labels[LBL_BOT_FN], 142, 437, 326, 28, 0.76f, 1.316f,
                           s->fn_open ? C_SONY_ORANGE : C_SOFT);
        label_set_text(s, (void *)s->labels[LBL_BOT_FN],
            s->fn_open ? "\xe5\x85\xb3\xe9\x97\xad Fn \xe9\x9d\xa2\xe6\x9d\xbf" : "\xe5\xbf\xab\xe6\x8d\xb7 Fn \xc2\xb7 \xe7\x82\xb9\xe6\x8c\x89\xe6\x88\x96\xe5\x8f\xb3\xe4\xbe\xa7\xe6\xa8\xaa\xe6\xbb\x91");
    } else {
        place_panel(s, (void *)s->panels[PNL_BTN_FN], -300, 0, 1, 1);
        place_label_scaled(s, (void *)s->labels[LBL_BOT_FN], -300, 0, 1, 1, 0.76f, 1.316f, C_DIM);
    }

    /* 左侧分类栏保持可见 */
    for (uint32_t i = 0; i < A7C2_MAX_TABS; i++) {
        int y = 46 + (int)i * 53;
        int is_act = (i == r_sel);
        const unsigned char *bg = is_act ? C_RAIL_BRIGHT[i] : C_RAIL_IDLE[i];
        place_panel(s, (void *)s->panels[PNL_TAB0 + i], 10, y, 76, 52);
        style_panel(s, (void *)s->panels[PNL_TAB0 + i], bg, C_TRANSPARENT, 0.0f);
        draw_rail_icon(s, i, y, bg);
    }

    /* 中间页列全部隐藏（二级页使用全宽） */
    for (uint32_t r = 0; r < A7C2_PAGE_ROWS; r++) {
        place_panel(s, (void *)s->panels[PNL_PAGE0 + r], -200, 0, 1, 1);
        place_panel(s, (void *)s->panels[PNL_PBADGE0 + r], -200, 0, 1, 1);
        place_label_scaled(s, (void *)s->labels[LBL_PNUM0 + r], -200, 0, 1, 1, 0.72f, 1.389f, C_DIM);
        place_label_scaled(s, (void *)s->labels[LBL_PAGE0 + r], -200, 0, 1, 1, 0.75f, 1.333f, C_DIM);
    }
    place_panel(s, (void *)s->panels[PNL_MORE_DOWN], -50, 0, 1, 1);

    /* 全宽行列表 */
    for (uint32_t r = 0; r < A7C2_SET_ROWS; r++) {
        int y = 52 + (int)r * 60;
        if (r < rows) {
            int is_act = (r + 1u == row_sel);
            int is_prs = (s->pressed_hit == HIT_ROW_BASE + (int)r);
            const unsigned char *bg = is_prs ? C_ROW_PRESS : (is_act ? C_SONY_ORANGE : C_COL3_BG);
            place_panel(s, (void *)s->panels[PNL_ROW0 + r], 102, y, 524, 54);
            style_panel(s, (void *)s->panels[PNL_ROW0 + r], bg, C_TRANSPARENT, 0.0f);
            if (in_pop) {
                uint32_t popup = menu + 0xfb20u;
                place_label_scaled(s, (void *)s->labels[LBL_ROW_NAME0 + r], 114, y + 12, 390, 30,
                                   0.82f, 1.220f, C_WHITE);
                set_label_from_src(s, LBL_ROW_NAME0 + r, (void *)s->labels[LBL_ROW_NAME0 + r], (void *)(popup + 0x1070u + r * 0x398u));
                place_label_scaled(s, (void *)s->labels[LBL_ROW_VAL0 + r], 550, y + 12, 64, 30,
                                   0.78f, 1.282f, C_WHITE);
                label_set_text(s, (void *)s->labels[LBL_ROW_VAL0 + r], is_act ? "OK" : "");
            } else {
                uint32_t btn = menu + 0x9350u + r * 0x1118u;
                place_label_scaled(s, (void *)s->labels[LBL_ROW_NAME0 + r], 114, y + 12, 322, 30,
                                   0.80f, 1.25f, C_WHITE);
                set_label_from_src(s, LBL_ROW_NAME0 + r, (void *)s->labels[LBL_ROW_NAME0 + r], (void *)(btn + 0x7c8u));
                place_label_scaled(s, (void *)s->labels[LBL_ROW_VAL0 + r], 438, y + 12, 178, 30,
                                   0.76f, 1.316f, C_VAL);
                set_label_from_src(s, LBL_ROW_VAL0 + r, (void *)s->labels[LBL_ROW_VAL0 + r], (void *)(btn + 0xb60u));
            }
        } else {
            place_panel(s, (void *)s->panels[PNL_ROW0 + r], -400, 0, 1, 1);
            place_label_scaled(s, (void *)s->labels[LBL_ROW_NAME0 + r], -400, 0, 1, 1, 0.80f, 1.25f, C_DIM);
            place_label_scaled(s, (void *)s->labels[LBL_ROW_VAL0 + r], -400, 0, 1, 1, 0.76f, 1.316f, C_DIM);
        }
    }
    if (s->fn_open) draw_fn_overlay(s);
    a7c2_after_draw(s, menu);
}

static void a7c2_sub_go_back(volatile struct a7c2_state *s, uint32_t menu, uint32_t now)
{
    if (s->sub_depth > 1u) {
        s->sub_depth--;
        s->sub_node = s->sub_stack[s->sub_depth - 1u];
    } else {
        s->sub_active = 0u;
        s->sub_depth = 0u;
        s->sub_node = 0u;
        s->last_mode = 0u;
        s->last_tab = 0u;
        s->last_page = 0u;
        s->last_row = 0u;
        s->fn_open = 0u;
    }
    s->sub_wait_ms = 0u;
    s->sub_wait_node = 0u;
    s->sub_pop_title_rid = 0u;
    s->in_sub = 0u;
    s->sub_redraw_until = now + 350u;
    s->need_rehide = 1u;
    push_key_native(s, KEY_MENU_PRESS);
    s->cooldown_until = now + 80u;
}

static void a7c2_sub_activate(volatile struct a7c2_state *s, uint32_t menu, unsigned row, uint32_t now)
{
    uint32_t btn = menu + 0x9350u + (row > 0u ? row - 1u : 0u) * 0x1118u;
    uint32_t child = 0u;
    s->sub_pressed_rid = ((get_u32_fn)FN_LABEL_GET_RESID)((void *)(btn + 0x7c8u));
    s->sub_pop_title_rid = s->sub_pressed_rid;
    s->sub_wait_ms = now ? now : 1u;
    s->sub_wait_title = s->sub_pressed_rid;
    s->sub_wait_node = 0u;
    s->sub_wait_name0 = ((get_u32_fn)FN_LABEL_GET_RESID)((void *)(menu + 0x9350u + 0x7c8u));
    if (s->sub_node) {
        if (((int (*)(uint32_t, unsigned, uint32_t *))(MT_NODE_IDX_CHILD))(s->sub_node, row, &child) == 1 && child)
            s->sub_wait_node = child;
        if (((int (*)(uint32_t, unsigned))(MT_NODE_SET_SEL_IDX))(s->sub_node, row) == 1) sync_refresh_rows(menu);
    }
    s->sub_redraw_until = now + 380u;
    s->fn_open = 0u;
    push_key_native(s, KEY_ENTER_PRESS);
}

static void a7c2_sub_tick(volatile struct a7c2_state *s, uint32_t menu, uint32_t mode, uint32_t now)
{
    int need_redraw = 0;
    s->sub_miss_ms = 0u;

    if (mode == 2u) {
        s->sub_wait_ms = 0u;
        s->sub_wait_node = 0u;
    } else if (s->sub_wait_ms && (uint32_t)(now - s->sub_wait_ms) >= 320u) {
        uint32_t nm0 = ((get_u32_fn)FN_LABEL_GET_RESID)((void *)(menu + 0x9350u + 0x7c8u));
        if (s->sub_wait_node && nm0 != s->sub_wait_name0 && rd32(s->sub_wait_node, 8u) > 0u) {
            if (s->sub_depth < 4u) {
                s->sub_stack[s->sub_depth] = s->sub_wait_node;
                s->sub_title_stack[s->sub_depth] = s->sub_wait_title;
                s->sub_depth++;
            } else {
                s->sub_stack[3] = s->sub_wait_node;
                s->sub_title_stack[3] = s->sub_wait_title;
            }
            s->sub_node = s->sub_wait_node;
            s->sub_pop_title_rid = 0u;
        }
        s->sub_wait_ms = 0u;
        s->sub_wait_node = 0u;
        s->sub_redraw_until = now + 320u;
        need_redraw = 1;
    }

    /* 方向键 / 确认 / 菜单 */
    if (s->pending_menu) {
        s->pending_menu = 0u; s->pending_v = 0; s->pending_h = 0; s->pending_ok = 0u;
        if (mode == 2u) {
            uint32_t view = find_setting_menu_view(menu);
            if (view) push_key_native(s, KEY_MENU_PRESS);
            else ((void (*)(uint32_t))MT_POPUP_CANCEL)(menu);
            s->sub_redraw_until = now + 250u;
            need_redraw = 1;
        } else {
            a7c2_sub_go_back(s, menu, now);
            return;
        }
    }
    int32_t pv = s->pending_v, ph = s->pending_h;
    uint32_t pok = s->pending_ok;
    s->pending_v = 0; s->pending_h = 0; s->pending_ok = 0u;

    if (s->sub_wait_ms) {
        pv = 0; ph = 0; pok = 0u;
    }
    if (mode == 2u) {
        uint32_t popup = menu + 0xfb20u;
        uint32_t view = find_setting_menu_view(menu);
        if (ph < 0) {
            if (view) push_key_native(s, KEY_MENU_PRESS);
            else ((void (*)(uint32_t))MT_POPUP_CANCEL)(menu);
            s->sub_redraw_until = now + 250u;
            need_redraw = 1;
        } else {
            if (pv != 0) {
                void (*popup_up)(uint32_t) = (void *)MT_POPUP_UP;
                void (*popup_down)(uint32_t) = (void *)MT_POPUP_DOWN;
                while (pv > 0) { popup_down(menu); pv--; }
                while (pv < 0) { popup_up(menu); pv++; }
                if (view) *(volatile uint32_t *)(view + 0x16cu) = rd32(menu, 0x1fcu);
                s->sub_redraw_until = now + 120u;
                need_redraw = 1;
            }
            if (pok) {
                a7c2_confirm_popup_option(s, menu, rd8(popup, 0x648du));
                s->sub_redraw_until = now + 220u;
                s->cooldown_until = now + 25u;
                need_redraw = 1;
            }
        }
    } else {
        if (s->pending_fn) {
            /* v30：Fn 在二级页里先退回主菜单（下一 tick 再按 Fn 切页签），
             * 同时发原生 MENU 让屏外原生行集回到主列表。 */
            s->pending_fn = 0u;
            s->fn_open = 0u;
            if (s->sub_depth > 1u) {
                s->sub_depth = 1u;
                s->sub_node = s->sub_stack[0];
            }
            a7c2_sub_go_back(s, menu, now);
            return;
        }
        if (s->fn_open && (pv != 0 || ph != 0 || pok)) {
            if (pv != 0) {
                int ns = (int)s->ui_sel + (int)pv;
                while (ns < 0) ns += 6;
                while (ns >= 6) ns -= 6;
                s->ui_sel = (uint32_t)ns;
                need_redraw = 1;
            } else if (ph != 0) {
                s->fn_open = 0u; s->last_mode = 0u;
                need_redraw = 1;
            } else if (pok) {
                unsigned fr = s->ui_sel; if (fr > 5u) fr = 5u;
                fn_act(s, fr, now);
                need_redraw = 1;
            }
        } else if (!s->fn_open) {
            uint32_t rows = s->sub_node ? rd32(s->sub_node, 8u) : 0u;
            unsigned sel = 1u;
            if (s->sub_node && rows >= 1u) {
                if (rows > A7C2_SET_ROWS) rows = A7C2_SET_ROWS;
                if (((int (*)(uint32_t, unsigned *))(MT_NODE_SEL_INDEX))(s->sub_node, &sel) != 1 || sel < 1u || sel > rows) sel = 1u;
            } else rows = 0u;
            if (ph < 0) {
                a7c2_sub_go_back(s, menu, now);
                return;
            }
            if (pv != 0 && rows >= 1u) {
                int32_t nr = (int32_t)sel + pv;
                while (nr < 1) nr += (int32_t)rows;
                while (nr > (int32_t)rows) nr -= (int32_t)rows;
                if (((int (*)(uint32_t, unsigned))(MT_NODE_SET_SEL_IDX))(s->sub_node, (unsigned)nr) == 1) {
                    sync_refresh_rows(menu);
                    s->hidden_menu = 0u; a7c2_hide_old_menu(s, menu, 1);
                    s->sub_redraw_until = now + 160u;
                    need_redraw = 1;
                }
            }
            if ((pok || ph > 0) && rows >= 1u) {
                a7c2_sub_activate(s, menu, sel, now);
                need_redraw = 1;
            }
        }
    }

    /* 触摸 */
    short x = 32767, y = 32767;
    ((mouse_pos_fn)FN_WS_MOUSE_POS)(s->system, 0u, &x, &y);
    int state = ((mouse_state_fn)FN_WS_MOUSE_STATE)(s->system, 0u, 0u);
    if (state == 5) {
        s->last_touch_state = 5u;
        if (x >= 0 && x < 640 && y >= 0 && y < 480) {
            int hit = a7c2_hit_sub((int)x, (int)y);
            if (!s->touching) {
                s->touching = 1u;
                s->touch_hit = hit;
                s->touch_cancelled = (hit == HIT_NONE) ? 1u : 0u;
                s->pressed_hit = hit;
                if (hit != HIT_NONE) need_redraw = 1;
            }
        }
    } else if (s->touching) {
        s->last_touch_state = (uint32_t)state;
        int hit = s->touch_hit;
        uint32_t cancelled = s->touch_cancelled;
        s->touching = 0u;
        s->touch_hit = HIT_NONE;
        if (s->pressed_hit != HIT_NONE) { s->pressed_hit = HIT_NONE; need_redraw = 1; }
        if (!cancelled && hit != HIT_NONE && !s->sub_wait_ms) {
            if (mode == 2u) {
                uint32_t popup = menu + 0xfb20u;
                if (hit == HIT_BTN_CLASSIC || hit == HIT_BTN_CLOSE || hit < HIT_ROW_BASE) {
                    uint32_t view = find_setting_menu_view(menu);
                    if (view) push_key_native(s, KEY_MENU_PRESS);
                    else ((void (*)(uint32_t))MT_POPUP_CANCEL)(menu);
                } else if (hit >= HIT_ROW_BASE && hit < HIT_ROW_BASE + A7C2_SET_ROWS) {
                    unsigned r = (unsigned)(hit - HIT_ROW_BASE);
                    int ti = ((int (*)(uint32_t))MT_POPUP_GET_COUNT)(popup);
                    unsigned total = (ti > 0) ? (unsigned)ti : 0u;
                    unsigned vis_cnt = rd8(popup, 0x6480u);
                    unsigned top = rd8(popup, 0x648cu);
                    if (r < vis_cnt && top + r < total) a7c2_confirm_popup_option(s, menu, r);
                }
                s->sub_redraw_until = now + 220u;
                s->cooldown_until = now + 25u;
                need_redraw = 1;
            } else if (hit == HIT_BTN_FN) {
                s->fn_open = s->fn_open ? 0u : 1u;
                s->ui_sel = 0u;
                s->last_mode = 0u;
                s->cooldown_until = now + 25u;
                need_redraw = 1;
            } else if (s->fn_open) {
                if (hit >= HIT_ROW_BASE && hit < HIT_ROW_BASE + 6) {
                    unsigned fr = (unsigned)(hit - HIT_ROW_BASE);
                    s->ui_sel = fr;
                    fn_act(s, fr, now);
                } else {
                    s->fn_open = 0u;
                    s->last_mode = 0u;
                }
                s->cooldown_until = now + 25u;
                need_redraw = 1;
            } else if (hit == HIT_BTN_CLASSIC) {
                a7c2_sub_go_back(s, menu, now);
                return;
            } else if (hit == HIT_BTN_CLOSE) {
                s->sub_active = 0u; s->sub_depth = 0u; s->sub_node = 0u;
                s->last_mode = 0u; s->last_tab = 0u; s->last_row = 0u; s->fn_open = 0u;
                a7c2_set_visible(s, 0u, 0);
                push_key_native(s, KEY_MENU_PRESS);
                s->cooldown_until = now + 50u;
                return;
            } else if (hit >= HIT_ROW_BASE && hit < HIT_ROW_BASE + A7C2_SET_ROWS) {
                unsigned r = (unsigned)(hit - HIT_ROW_BASE) + 1u;
                uint32_t rows = s->sub_node ? rd32(s->sub_node, 8u) : 0u;
                if (rows > A7C2_SET_ROWS) rows = A7C2_SET_ROWS;
                if (r <= rows) {
                    a7c2_sub_activate(s, menu, r, now);
                    need_redraw = 1;
                }
            }
        }
    }

    if (need_redraw || (s->sub_redraw_until && (int32_t)(now - s->sub_redraw_until) < 0)) {
        a7c2_draw_sub(s, mode, menu, now);
    }
}

static int a7c2_hit_test(int x, int y) {
    if (x >= 0 && x <= 140 && y >= 426 && y <= 479) return HIT_BTN_CLASSIC;
    if (x >= 141 && x <= 479 && y >= 426 && y <= 479) return HIT_BTN_FN;
    if (x >= 480 && x <= 639 && y >= 426 && y <= 479) return HIT_BTN_CLOSE;
    if (x >= 0 && x <= 90 && y >= 40 && y <= 425) {
        int dy = y - 46;
        if (dy < 0) dy = 0;
        int idx = 0;
        while (dy >= 53 && idx < A7C2_MAX_TABS - 1) { dy -= 53; idx++; }
        return HIT_TAB_BASE + idx;
    }
    if (x >= 91 && x <= 294 && y >= 44 && y <= 425) {
        int dy = y - 50;
        if (dy < 0) dy = 0;
        int idx = 0;
        while (dy >= 52 && idx < A7C2_PAGE_ROWS - 1) { dy -= 52; idx++; }
        return HIT_PAGE_BASE + idx;
    }
    if (x >= 295 && x <= 639 && y >= 44 && y <= 425) {
        int dy = y - 52;
        if (dy < 0) dy = 0;
        int idx = 0;
        while (dy >= 60 && idx < A7C2_SET_ROWS - 1) { dy -= 60; idx++; }
        return HIT_ROW_BASE + idx;
    }
    return HIT_NONE;
}

static void a7c2_set_visible(volatile struct a7c2_state *s, uint32_t menu, int vis) {
    if (vis) {
        s->hidden_menu = 0u;          /* force: native may have reset its own pos while we were hidden */
        s->restore_after_ms = 0u;
        a7c2_hide_old_menu(s, menu, 1);
    } else {
        /* v26：关闭覆盖层时不要把原生菜单立刻拉回 0，否则 MENU 关闭/OpenGate
         * 触发的原生重排瞬间会闪回老菜单。先保持隐藏，250ms 后由 tick 轮询按需恢复；
         * 需要立刻交还原生界面的路径（经典菜单/屏幕校色）会显式调用 hide(...,0)。*/
        uint32_t ra = now_ms() + 250u;
        if (s->visible || !s->restore_after_ms) s->restore_after_ms = ra ? ra : 1u;
        s->need_rehide = 0u;
    }
    if (s->visible == vis) return;
    s->visible = vis;
    a7c2_set_vis_flag(vis);
    if (s->layer) {
        if (vis) ((unary_fn)FN_LAYER_MOVE_LAST)(s->layer);
        ((bool_fn)FN_LAYER_SET_ACTIVE)(s->layer, vis ? 1 : 0);
    }
    s->pressed_hit = HIT_NONE;
    s->touching = 0u;
    s->drag_mode = 0u;
    s->fn_open = 0u;
    s->pending_fn = 0u;
    s->pending_v = 0;
    s->pending_h = 0;
    s->pending_ok = 0u;
    s->pending_menu = 0u;
    if (vis) s->last_touch_state = 0u;
}

/* Confirm popup option cleanly (exact match to MenuTouchFull.mod: single KEY_ENTER_PRESS, zero hang!). */
static void a7c2_confirm_popup_option(volatile struct a7c2_state *s, uint32_t menu, unsigned r) {
    uint32_t popup = menu + 0xfb20u;
    unsigned top = rd8(popup, 0x648cu);
    unsigned tgt_item = top + r;
    ((void (*)(uint32_t, uint32_t))MT_POPUP_SET_ROW)(popup, r);
    *(volatile uint32_t *)(menu + 0x1fcu) = tgt_item;
    uint32_t view = find_setting_menu_view(menu);
    if (view) {
        *(volatile uint32_t *)(view + 0x16cu) = tgt_item;
        push_key_native(s, KEY_ENTER_PRESS);
    } else {
        ((void (*)(uint32_t))MT_POPUP_CONFIRM)(popup);
    }
    s->last_mode = 0u; /* Force immediate redraw when popup closes and new value appears */
}



/* ===== 对焦包围执行器（放在菜单 tick 里，等同 look203 的 UI 上下文）=====
 * 状态全部存 A7C2_STATE 尾部字段（bss），避免 mod 出现 .data（SMOD v2 拒绝）。
 * 按键用 valloc(QID_MAIN)+snd —— 与 look203.c 相同的调用方式。
 *
 * FW2.00：GOT 槽位从 2.00 官方包 libObj.so 的 .rel.plt 里查出：
 *   osal_valloc_msg_wait r_offset=0x013d0fe8
 *   osal_snd_msg          r_offset=0x013d173c
 */
#define BK_GOT_VALLOC 0x013d0fe8u
#define BK_GOT_SND    0x013d173cu
#define BK_QID_MAIN   0x007a0020u

static int bk_send(uint32_t key, uint32_t st, uint32_t ex)
{
    int (*valloc)(uint32_t, void **, uint32_t, uint32_t);
    int (*snd)(uint32_t, void *);
    uint32_t base = (uint32_t)(FN_EVMGR_SLOT - 0x01488ea0u);
    void *msg = 0;
    int rc;
    if (!base) return -1;
    valloc = *(int (**)(uint32_t, void **, uint32_t, uint32_t))(uintptr_t)(base + BK_GOT_VALLOC);
    snd    = *(int (**)(uint32_t, void *))(uintptr_t)(base + BK_GOT_SND);
    if (!valloc || !snd) return -2;
    rc = valloc(BK_QID_MAIN, &msg, 16u, 1u);
    if (rc != 0 || !msg) return -3;
    ((uint32_t *)msg)[0] = key;
    ((uint32_t *)msg)[1] = 0u;
    ((uint32_t *)msg)[2] = st;
    ((uint32_t *)msg)[3] = ex;
    __asm__ volatile("dsb" ::: "memory");
    return snd(BK_QID_MAIN, msg);
}

static uint32_t bk_next_n(uint32_t n)
{
    /* 档位 5 / 10 / 15 / 20 / 25 / 30（回到之前的 5 起步） */
    if (n < 5u || n >= 30u) return 5u;
    n += 5u;
    return (n > 30u) ? 30u : n;
}

static void bk_tick(volatile struct a7c2_state *s, uint32_t now)
{
    int32_t d;
    if (!s->bk_run) return;
    d = (int32_t)(now - s->bk_due);
    if (d < 0) return;
    switch (s->bk_ph) {
    case 0:                                   /* S1 半按：MF 下也需要，先唤醒测光/对焦 */
        if (bk_send(0x1A00000Du, 1u, 0u) < 0) { s->bk_run = 0; s->bk_ph = 0; break; } /* 2.00 暂未接通 */
        s->bk_due = now + 60u;
        s->bk_ph = 1;
        break;
    case 1:                                   /* S2 全按 */
        bk_send(0x1A00000Eu, 1u, 0u);
        s->bk_due = now + 25u;
        s->bk_ph = 2;
        break;
    case 2:                                   /* 抬起 S2 + S1 */
        bk_send(0x1A00000Eu, 0u, 0u);
        bk_send(0x1A00000Du, 0u, 0u);
        s->bk_n++;
        a7c2_trace_ev(s, "BKS", s->bk_n);
        if (s->bk_n >= s->bkt_n || s->bkt_n == 0u) {
            s->bk_run = 0;
            break;
        }
        s->bk_ph = 3;
        s->bk_due = now + s->bkt_wait;
        break;
    case 3:                                   /* 对焦步进按下 */
        bk_send(0x1A000025u, 1u, s->bkt_step);
        s->bk_due = now + 25u;
        s->bk_ph = 4;
        break;
    default:                                  /* 对焦步进抬起 */
        bk_send(0x1A000025u, 0u, s->bkt_step);
        s->bk_ph = 0;
        s->bk_due = now + 50u;
        break;
    }
}

static void bk_start(volatile struct a7c2_state *s, uint32_t now)
{
    s->bk_n = 0;
    s->bk_ph = 0;
    s->bk_due = now + (s->bkt_delay ? s->bkt_delay : 3000u);
    s->bk_run = 1;
    a7c2_trace_ev(s, "BKSTART", s->bkt_n);
    /* 立刻回取景界面：倒计时/拍摄过程不挡视野（菜单关闭后 tick 仍在跑）*/
    a7c2_set_visible(s, 0u, 0);
    push_key_native(s, KEY_MENU_PRESS);
    s->cooldown_until = now + 150u;
}

static void a7c2_tick(void *self) {
    volatile struct a7c2_state *s = A7C2_STATE;
    if (s->magic != A7C2_MAGIC || !s->attached) return;
    if (self != (void *)s->ticker_buf || current_tid() != s->tid) return;

    uint32_t now = now_ms();
    if ((now - s->last_tick_ms) < 8u) return;
    s->last_tick_ms = now;
    s->frame_now_ms = now;

    /* v30：菜单内按 Play 的延迟第二步：菜单关闭动画走完后再注入原生 Play，切回放界面 */
    if (s->play_phase && (int32_t)(now - s->play_at_ms) >= 0) {
        s->play_phase = 0u;
        push_key_native(s, KEY_PLAY_PRESS);
    }

    {
        uint32_t sec = now / 1000u;
        if (sec != s->hb_sec) {
            unsigned mhb = detect_menu_mode(s, 0);
            s->hb_sec = sec;
            a7c2_trace_ev(s, "HB", (unsigned)(mhb * 1000u + (unsigned)s->in_sub * 100u + (unsigned)(s->visible ? 1u : 0u)));
        }
    }
    if (s->bkt_n == 0u && s->bkt_step == 0u) {   /* 首次运行：默认 3 张 / 步进 5 / 间隔1.5s / 倒计时3s */
        s->bkt_n = 5u; s->bkt_step = 5u; s->bkt_wait = 1500u; s->bkt_delay = 3000u;
    }
    bk_tick(s, now);   /* 对焦包围：在菜单 tick 里跑（与 look203 同环境） */

    /* v16: 去掉每 512ms 无条件 MOVE_LAST + SET_ACTIVE 的"抢图层"操作：
     * 它会打断原生菜单动画并造成周期卡顿/偶发盖到旧菜单；改为只在显示/切模式时置顶一次。*/

    uint32_t menu = 0u;
    uint32_t mode = detect_menu_mode(s, &menu);
    if (s->trace_cnt < 20u) a7c2_trace(s, "TIN", mode);

    /* v33：快门退出。菜单打开时按快门（轻按 S1 / 全按 S2）按原厂逻辑直接回拍摄界面：
     * 先清掉全部菜单/子页/快捷 Fn/触摸瞬态，再隐藏覆盖层并用原生 MENU 干净关闭原生菜单
     * （与 MENU 顶层关闭、Play 退出同一条已验证稳定的路径），不向原生注入任何快门事件，
     * 避免误拍或半按卡住。过渡期内保持旧菜单屏外，防止闪回。*/
    if (s->pending_shutter_exit) {
        s->pending_shutter_exit = 0u;
        s->pending_play = 0u; s->play_phase = 0u;
        s->pending_v = 0; s->pending_h = 0; s->pending_ok = 0u;
        s->pending_menu = 0u; s->pending_fn = 0u;
        s->sub_active = 0u; s->sub_depth = 0u; s->sub_node = 0u;
        s->sub_resume_ms = 0u; s->sub_miss_ms = 0u; s->sub_wait_ms = 0u;
        s->in_sub = 0; s->fn_open = 0u;
        s->drag_mode = 0u; s->touching = 0u; s->pressed_hit = HIT_NONE;
        s->last_mode = 0u; s->last_row = 0u; s->last_page = 0u;
        s->shutter_guard_until = s->shutter_rel_seen ? 0u : (now + 500u);
        s->shutter_rel_seen = 0u;
        s->exit_hold_until = now + (mode == 2u ? 420u : 320u);
        s->exit_retry_at = now + 130u;
        s->exit_retries = (mode == 2u) ? 2u : 0u;
        a7c2_set_visible(s, 0u, 0);
        if (menu) push_key_native(s, KEY_MENU_PRESS);
        s->cooldown_until = now + 300u;
        a7c2_trace_ev(s, "SHUT", menu);
        return;
    }

    /* v33：快门关菜单过渡期（约 320ms，覆盖原生 ViewSettingMenu 关闭动画）。
     * 保持覆盖层隐藏 + 原生菜单压在屏外，避免下一帧又在关闭途中重画新菜单/闪回老菜单。*/
    if (s->exit_hold_until) {
        if ((int32_t)(now - s->exit_hold_until) < 0) {
            if (menu) a7c2_hide_old_menu(s, menu, 1);
            if (!menu || !mode) {
                s->exit_retries = 0u;
            } else if (s->exit_retries && (int32_t)(now - s->exit_retry_at) >= 0) {
                /* 弹出选项抽屉时第一次 MENU 只关抽屉：若原生菜单仍在，再补关一次。
                 * 与菜单内 MENU 返回同一套逻辑，确保一次快门直接回到拍摄界面。*/
                if (mode == 2u) {
                    uint32_t view = find_setting_menu_view(menu);
                    if (view) push_key_native(s, KEY_MENU_PRESS);
                    else ((void (*)(uint32_t))MT_POPUP_CANCEL)(menu);
                } else {
                    push_key_native(s, KEY_MENU_PRESS);
                }
                s->exit_retries--;
                s->exit_retry_at = now + 140u;
                if ((int32_t)(now + 220u - s->exit_hold_until) > 0)
                    s->exit_hold_until = now + 220u;
            }
            return;
        }
        s->exit_hold_until = 0u;
        s->exit_retries = 0u;
    }

    /* v30：Play 键：用原生 MENU 干净关闭菜单（不闪老菜单/不卡死），
     * 延时 230ms 再注入原生 Play press 进入回放界面。 */
    if (s->pending_play) {
        s->pending_play = 0u;
        s->pending_shutter_exit = 0u;
        s->shutter_rel_seen = 0u;
        s->pending_v = 0; s->pending_h = 0; s->pending_ok = 0u;
        s->pending_menu = 0u; s->pending_fn = 0u;
        s->sub_active = 0u; s->sub_depth = 0u; s->sub_node = 0u;
        s->in_sub = 0; s->fn_open = 0u;
        a7c2_set_visible(s, 0u, 0);
        if (menu) push_key_native(s, KEY_MENU_PRESS);
        s->play_phase = 1u;
        s->play_at_ms = now + 230u;
        s->cooldown_until = now + 300u;
        s->last_mode = 0u;
        a7c2_trace_ev(s, "PLAYKEY", menu);
        return;
    }

    if (s->sub_active) {
        uint32_t smenu = menu ? menu : s->hidden_menu;
        if (smenu) {
            if (!menu) {
                if (!s->sub_miss_ms) s->sub_miss_ms = now ? now : 1u;
                if ((uint32_t)(now - s->sub_miss_ms) <= 300u) {
                    a7c2_sub_tick(s, smenu, 0u, now);
                    return;
                }
                s->sub_active = 0u; s->sub_depth = 0u; s->sub_node = 0u; s->sub_miss_ms = 0u;
            } else {
                s->sub_miss_ms = 0u;
                a7c2_sub_tick(s, smenu, mode, now);
                return;
            }
        } else {
            s->sub_active = 0u; s->sub_depth = 0u; s->sub_node = 0u;
        }
    }

    /* v26：覆盖层隐藏时，轮询原生菜单对象是否被复用（拍摄界面 Fn 菜单等）。
     * 只有对象头仍有效才恢复坐标；关闭后先等 250ms，避免 MENU 关闭动画期间闪回老菜单。*/
    if (!s->visible && s->hidden_menu) {
        uint32_t hm = s->hidden_menu;
        if (!a7c2_menu_obj_valid(hm)) {
            s->hidden_menu = 0u;
        } else if (!s->restore_after_ms || (int32_t)(now - s->restore_after_ms) >= 0) {
            int fn_on = ((int (*)(void))MT_FN_EXISTS)();
            if (fn_on || lookup_live_menu(s) == hm) {
                a7c2_restore_menu_pos(hm);
            }
        }
    }

    if ((!mode || !menu) &&
        !(menu && s->in_sub == 1u && (uint32_t)(now - s->sub_enter_ms) <= 900u)) {
        /* v26：OpenGate 应用后原生 UI 可能短暂重排，期间保持覆盖层并持续压住原生菜单，
         * 避免跳回老菜单；超时后仍按正常关闭流程处理。*/
        if (s->visible && s->in_sub == 0 && s->og_reopen_at &&
            (int32_t)(now - s->og_reopen_at) >= 0) {
            if (s->og_reopen_tries < 2u) {
                s->og_reopen_tries++;
                s->og_reopen_at = now + 450u;
                if (s->hidden_menu) a7c2_hide_old_menu(s, s->hidden_menu, 1);
                push_key_native(s, KEY_MENU_PRESS);   /* 重开原生菜单，让新菜单重新接管 */
                s->og_hold_until = now + 2200u;
                s->last_mode = 0u;
            } else {
                s->og_reopen_at = 0u;
                s->og_reopen_tries = 0u;
            }
            s->close_seen_ms = 0u;
            return;
        }
        if (s->visible && s->in_sub == 0 && s->og_hold_until &&
            (int32_t)(now - s->og_hold_until) < 0) {
            if (s->hidden_menu) a7c2_hide_old_menu(s, s->hidden_menu, 1);
            s->close_seen_ms = 0u;
            return;
        }
        if (s->og_reopen_at) { s->og_reopen_at = 0u; s->og_reopen_tries = 0u; }
        /* v16: 原生菜单刷新/切换动画的瞬间 mode 会短暂为 0。
         * 此时保持覆盖层和旧菜单隐藏 120ms，避免"闪回老菜单"；超过 120ms 才认为真的关了。*/
        if (s->visible && s->in_sub == 0) {
            if (!s->close_seen_ms) {
                s->close_seen_ms = now ? now : 1u;
                if (s->hidden_menu) a7c2_hide_old_menu(s, s->hidden_menu, 1);
                return;
            }
            if ((uint32_t)(now - s->close_seen_ms) < 150u) {
                if (s->hidden_menu) a7c2_hide_old_menu(s, s->hidden_menu, 1);
                return;
            }
        }
        s->close_seen_ms = 0u;
        /* 菜单已关闭：无条件清掉"让出/等子屏幕"状态。
         * 否则在插件页点过 mod 后，下次打开菜单仍是让出状态 → 看到原生菜单而不是我们的。*/
        a7c2_trace_ev(s, "M0", (unsigned)(mode * 100u + (menu ? 1u : 0u)));
        s->in_sub = 0;
        s->sub_resume_ms = 0u;
        s->fn_open = 0u;
        s->pending_fn = 0u;
        s->drag_mode = 0u;
        if (!lookup_live_menu(s)) {
            /* v26：保留 hidden_menu 供后续 Fn 菜单/原生菜单复用时恢复坐标。*/
            s->classic_bypass = 0;
            s->focus_col = 1;
        }
        a7c2_set_visible(s, 0u, 0);
        return;
    }
    s->close_seen_ms = 0u;
    s->og_reopen_at = 0u;
    s->og_reopen_tries = 0u;

    /* Zero-flash handoff: wait up to 300ms after ENTER to see if popup opened (stay visible!) or sub-screen opened (hide!) */
    if (s->in_sub == 1) {
        if (mode == 2u) {
            /* Standard Level-2 Popup opened -> ZERO FLASH (old menu offscreen)! Morph Col 3 to Option Drawer! */
            s->in_sub = 0;
        } else if ((now - s->sub_enter_ms) >= 350u) {
            uint32_t btn = menu + 0x9350u + (s->last_row > 0u ? (s->last_row - 1u) : 0u) * 0x1118u;
            uint32_t nm0 = ((get_u32_fn)FN_LABEL_GET_RESID)((void *)(menu + 0x9350u + 0x7c8u));
            uint32_t cur_val = ((get_u32_fn)FN_LABEL_GET_RESID)((void *)(btn + 0xb60u));
            if (s->sub_enter_node && rd32(s->sub_enter_node, 0u) == MT_VT_SETTING_NODE &&
                rd32(s->sub_enter_node, 8u) > 0u && nm0 != s->sub_orig_name0) {
                /* v25：原生没有跳去别的界面，而是在同一个菜单里换成了下级行集。
                 * 接管为我们的全宽二级页，原生继续在屏外负责行绑定与取值。*/
                s->in_sub = 0u;
                s->sub_active = 1u;
                s->sub_depth = 1u;
                s->sub_stack[0] = s->sub_enter_node;
                s->sub_title_stack[0] = s->sub_pressed_rid;
                s->sub_node = s->sub_enter_node;
                s->sub_pop_title_rid = 0u;
                s->sub_wait_ms = 0u; s->sub_wait_node = 0u;
                s->sub_redraw_until = now + 400u;
                s->last_mode = 0u; s->last_row = 0u; s->last_page = 0u;
                s->fn_open = 0u;
                a7c2_hide_old_menu(s, menu, 1);
                return;
            }
            if (cur_val != s->sub_orig_val) {
                /* Instant inline toggle (e.g. On/Off) -> stay visible & redraw new value! */
                s->in_sub = 0;
                s->last_row = 0u;
            } else {
                /* 只有"真的打开了原生子屏幕"才让出。插件页(tab7)的行是 mod 行，
                 * 点完并不开子屏幕 —— 若在此让出，就会看到原生菜单（用户反馈的"点进去回到原菜单"）。*/
                uint32_t root_chk = rd32(menu, 0x186acu);
                unsigned tchk = 0u;
                int is_mods = 0;
                if (root_chk &&
                    ((int (*)(uint32_t, unsigned *))(MT_NODE_SEL_INDEX))(root_chk, &tchk) == 1 &&
                    tchk == 7u) {
                    is_mods = 1;
                }
                if (is_mods) {
                    s->in_sub = 0;      /* 留在我们自己的菜单里 */
                    s->last_row = 0u;
                    a7c2_hide_old_menu(s, menu, 1);
                } else {
                    /* v24：原厂二级页不再让出（以前会让出并跳回老菜单，且很难返回）。
                     * 立刻发 MENU_PRESS 让原厂退回主列表，保持我们的覆盖层与状态，
                     * 并在底部显示提示：该功能请从左下角「原生菜单」进入。*/
                    s->in_sub = 0;
                    s->notice_row = (s->last_row > 0u) ? (s->last_row - 1u) : 0u;
                    s->notice_until = now + 2800u;
                    s->last_row = 0u;
                    s->last_mode = 0u;
                    s->need_rehide = 1u;
                    push_key_native(s, KEY_MENU_PRESS);
                    a7c2_hide_old_menu(s, menu, 1);
                }
            }
        } else {
            a7c2_hide_old_menu(s, menu, 1);
            return;
        }
    } else if (s->in_sub == 2) {
        a7c2_trace_ev(s, "S2", (unsigned)(mode * 10u + s->sub_resume_ms));
        if (mode == 2u) {
            s->in_sub = 0;
            s->sub_resume_ms = 0u;
        } else if (s->sub_resume_ms == 1u) {
            s->sub_resume_ms = now + 150u;
            return;
        } else if (s->sub_resume_ms > 1u && (int32_t)(now - s->sub_resume_ms) >= 0) {
            a7c2_trace_ev(s, "RES", mode);
            s->in_sub = 0;
            s->sub_resume_ms = 0u;
        } else {
            if ((int32_t)(now - s->sub_enter_ms) > 3000) {
                a7c2_trace_ev(s, "RESTO", mode);
                s->in_sub = 0;      /* 超时兜底：不让"让出"变成永久 */
                s->sub_resume_ms = 0u;
            } else {
                a7c2_hide_old_menu(s, 0u, 0);
                a7c2_set_visible(s, 0u, 0);
                return;
            }
        }
    }

    if (s->classic_bypass) {
        a7c2_hide_old_menu(s, 0u, 0);
        a7c2_set_visible(s, 0u, 0);
        return;
    }

    uint32_t root = rd32(menu, 0x186acu);
    if (!root || rd32(root, 0u) != MT_VT_SETTING_NODE) {
        a7c2_set_visible(s, 0u, 0);
        return;
    }

    int (*selected_index)(uint32_t, unsigned *) = (void *)MT_NODE_SEL_INDEX;
    int (*indexed_child)(uint32_t, unsigned, uint32_t *) = (void *)MT_NODE_IDX_CHILD;
    int (*set_selected_index)(uint32_t, unsigned) = (void *)MT_NODE_SET_SEL_IDX;

    unsigned tabs = rd32(root, 8u), tab_sel = 0u;
    if (tabs < 1u || tabs > A7C2_MAX_TABS ||
        selected_index(root, &tab_sel) != 1 || tab_sel < 1u || tab_sel > tabs) {
        a7c2_set_visible(s, 0u, 0);
        return;
    }

    /* 插件页(7)原来是直接隐藏、交回原生；现在要在这页上叠快门音行，所以放行。
     * 该页是 mlv2 造的假页，行数不可信 -> 下面夹住 rows，并且触摸绝不越界转原生。 */

    uint32_t tab_node = 0u;
    if (indexed_child(root, tab_sel, &tab_node) != 1 || !tab_node || !rd32(tab_node, 0u)) {
        a7c2_set_visible(s, 0u, 0);
        return;
    }
    unsigned pages = rd32(tab_node, 8u), page_sel = 0u;
    uint32_t page_node = 0u;
    if (pages < 1u || pages > 32u ||
        selected_index(tab_node, &page_sel) != 1 || page_sel < 1u || page_sel > pages ||
        indexed_child(tab_node, page_sel, &page_node) != 1 || !page_node || !rd32(page_node, 0u)) {
        a7c2_set_visible(s, 0u, 0);
        return;
    }
    unsigned rows = rd32(page_node, 8u), row_sel = 0u;
    if (rows < 1u || rows > A7C2_SET_ROWS || selected_index(page_node, &row_sel) != 1) {
        row_sel = 1u;
    }
    if (rows > A7C2_SET_ROWS) rows = A7C2_SET_ROWS;
    s->cur_page_node = page_node;
    {
        uint32_t gv = (tab_sel << 24) | (pages << 12) | rows;
        if (gv != s->got_last) {
            s->got_last = gv;
            a7c2_trace_ev(s, "GOT", gv);
            s->sc_row = (tab_sel == 7u && page_sel == 1u) ? find_sc_row(menu, rows) : 0u;
        }
    }

    uint32_t pop_top = 0u, pop_sel = 0u, pop_tot = 0u;
    if (mode == 2u) {
        uint32_t popup = menu + 0xfb20u;
        int (*popup_get_count)(uint32_t) = (void *)MT_POPUP_GET_COUNT;
        int ti = popup_get_count(popup);
        pop_tot = (ti > 0) ? (uint32_t)ti : 0u;
        pop_top = rd8(popup, 0x648cu);
        pop_sel = rd8(popup, 0x648du);
        if (pop_tot < 1u) {
            a7c2_set_visible(s, 0u, 0);
            return;
        }
    }

    if (tab_sel == 7u && s->sfx_dirty) sfx_refresh(s);

    int need_redraw = 0;
    if (!s->visible) {
        s->page_scroll = 0;
        if (s->focus_col < 0 || s->focus_col > 2) s->focus_col = 1;
        a7c2_sync_page_scroll(s, page_sel, pages);
        a7c2_trace(s, "FD", row_sel);
        a7c2_draw(s, mode, menu, root, tab_sel, page_sel, pages, row_sel, rows);
        a7c2_set_visible(s, menu, 1);
        a7c2_trace(s, "VIS", 1);
        s->last_mode = mode;
        s->last_tab = tab_sel;
        s->last_page = page_sel;
        s->last_row = row_sel;
        s->last_pages_cnt = pages;
        s->last_rows_cnt = rows;
        s->last_pop_top = pop_top;
        s->last_pop_sel = pop_sel;
        s->last_pop_tot = pop_tot;
        s->last_focus_col = s->focus_col;
        s->cooldown_until = now + 20u;
        return;
    }

    /* Keep old menu hidden at GPU level while MenuA7C2 is active */
    a7c2_hide_old_menu(s, menu, 1);

    /* ---- v19: OpenGate 补丁在 tick 安全点执行（不在触摸/按键回调内阻塞）----
     * v32：入口已禁用；这里只清掉任何遗留请求，绝不再调用 og_apply 热改 av-cam。*/
    if (s->og_req) {
        s->og_req = 0u;
        s->og_req_mode = 0u;
        s->og_arm_ms = 0u;
        s->og_pend_mode = 0u;
        s->og_err = 0u;
    }
    if (0) {
        uint32_t rq = 0u;
        uint32_t rm = 0u;
        s->og_req = 0u;
        s->og_reopen_at = 0u;
        s->og_reopen_tries = 0u;
        /* v26：OpenGate 改写视频表后相机原生 UI 会短暂重排，期间锁住覆盖层，
         * 防止 !mode 分支把屏幕交回老菜单。*/
        s->og_hold_until = now + 2500u;
        s->close_seen_ms = 0u;
        a7c2_hide_old_menu(s, menu, 1);
        if (s->layer) ((unary_fn)FN_LAYER_MOVE_LAST)(s->layer);
        /* v30：恢复 v28 的电影模式门禁（v29 误判 getMovieModeStatus 为能力标志删掉了）。
         * 在拍照档打开 OpenGate，再切到电影 4K24/HD24 录制；在电影档/录制中热改
         * sensor timing 直接重启，因此在执行前再查一次，被拦时明确显示“先切拍照”。*/
        if (rq == 1u && og_is_movie_or_rec()) {
            s->og_on = 0u;
            s->og_mode = 0u;
            s->og_err = 5u;
            s->og_hold_until = now + 800u;
        } else if (rq == 1u) {
            /* v24：超采路线会改写/占用 timing 与 YC 表，导致 OpenGate 预扫找不到原厂 rt_t18（E5）。
             * 开启 OG 前先退回原厂读取路线（不改变当前拍摄模式，仅撤掉超采补丁）。*/
            if (s->k6_on) { (void)k6_apply(0); s->k6_on = 0u; }
            if (hr_state_4k() == 1) hr_apply_4k(0);
            if (hr_state_hd() == 1) hr_hd_toggle_s(s);
            int rc = og_apply(1, (int)rm);
            if (rc == 0) {
                s->og_on = 1u;
                s->og_mode = rm;
                s->og_err = 0u;
            } else {
                s->og_on = 0u;
                s->og_mode = 0u;
                s->og_err = (uint32_t)(-rc);
            }
        } else {
            int rc = og_apply(0, (int)rm);
            if (rc == 0) {
                s->og_on = 0u;
                s->og_mode = 0u;
                s->og_err = 0u;
            } else {
                s->og_err = (uint32_t)(-rc);
            }
        }
        /* 扫描期间可能耗时数百毫秒：刷新时间戳/触摸状态，并重新获取菜单对象指针，
         * 防止原生重建菜单后继续操作旧指针。*/
        now = now_ms();
        s->frame_now_ms = now;
        uint32_t m2 = lookup_live_menu(s);
        if (m2) {
            s->hidden_menu = 0u;
            s->need_rehide = 1u;
            a7c2_hide_old_menu(s, m2, 1);
            if (s->layer) ((unary_fn)FN_LAYER_MOVE_LAST)(s->layer);
        }
        s->touching = 0u; s->touch_hit = HIT_NONE; s->touch_cancelled = 0u;
        s->pressed_hit = HIT_NONE;
        s->last_mode = 0u;
        s->cooldown_until = now + 80u;
        if (!m2) {
            /* v28：原生菜单被视频表刷新关掉时不要继续使用旧 menu/root 指针；
             * 保持覆盖层并定时发 MENU 重开原生菜单，让新菜单自动接管显示。*/
            if (s->hidden_menu) a7c2_hide_old_menu(s, s->hidden_menu, 1);
            s->og_hold_until = now + 3000u;
            s->og_reopen_at = now + 260u;
            s->og_reopen_tries = 0u;
            return;
        }
        s->og_hold_until = now + 1200u;
        if (m2 != menu) {
            /* 原生菜单对象已重建：本 tick 不再用旧 menu/root 指针，下一 tick 重新解析。*/
            return;
        }
    }

    /* ---- 1. Hardware D-Pad & Wheel (1:1 Sony A7 IV / A7C II 3-Column Nav) ---- */
    if (s->pending_menu) {
        s->pending_menu = 0u;
        s->pending_v = 0;
        s->pending_h = 0;
        s->pending_ok = 0u;
        if (mode == 2u) {
            uint32_t view = find_setting_menu_view(menu);
            if (view) push_key_native(s, KEY_MENU_PRESS);
            else ((void (*)(uint32_t))MT_POPUP_CANCEL)(menu);
            s->cooldown_until = now + 20u;
            return;
        }
        /* v30：MENU 按官方逻辑逐级返回：快捷 Fn 面板 → 插件虚拟页 → 关闭菜单 */
        if (s->fn_open) {
            s->fn_open = 0u;
            s->last_mode = 0u;
            s->pending_fn = 0u;
            need_redraw = 1;
        } else if (tab_sel == 7u && s->vpg >= 2u) {
            s->vpg = 1u;
            s->ui_sel = 0u;
            s->last_mode = 0u;
            s->pending_fn = 0u;
            need_redraw = 1;
        } else {
            a7c2_set_visible(s, 0u, 0);
            push_key_native(s, KEY_MENU_PRESS);
            s->cooldown_until = now + 50u;
            return;
        }
    }

    int32_t pv = s->pending_v;
    int32_t ph = s->pending_h;
    uint32_t pok = s->pending_ok;
    s->pending_v = 0;
    s->pending_h = 0;
    s->pending_ok = 0u;

    if (mode == 2u) {
        s->pending_fn = 0u;
        uint32_t popup = menu + 0xfb20u;
        uint32_t view = find_setting_menu_view(menu);
        if (ph < 0) {
            if (view) push_key_native(s, KEY_MENU_PRESS);
            else ((void (*)(uint32_t))MT_POPUP_CANCEL)(menu);
            s->cooldown_until = now + 20u;
            return;
        }
        if (pv != 0) {
            void (*popup_up)(uint32_t) = (void *)MT_POPUP_UP;
            void (*popup_down)(uint32_t) = (void *)MT_POPUP_DOWN;
            while (pv > 0) { popup_down(menu); pv--; }
            while (pv < 0) { popup_up(menu); pv++; }
            if (view) *(volatile uint32_t *)(view + 0x16cu) = rd32(menu, 0x1fcu);
            need_redraw = 1;
        }
        if (pok) {
            a7c2_confirm_popup_option(s, menu, rd8(popup, 0x648du));
            s->cooldown_until = now + 20u;
            return;
        }
    } else {
        int handled = 0;
        /* v30：物理 Fn 键按官方逻辑切到下一个顶层页签（原先是开关快捷 Fn 面板，会导致
         * 与按键语义冲突）。切换后下一 tick 重新解析，干净重绘。*/
        if (s->pending_fn) {
            s->pending_fn = 0u;
            s->fn_open = 0u;
            int switched = 0;
            int32_t rail = (int32_t)tab_to_rail(tab_sel);
            for (int tries = 0; tries < (int)A7C2_MAX_TABS; tries++) {
                rail++;
                if (rail >= (int32_t)A7C2_MAX_TABS) rail = 0;
                unsigned tgt = RAIL_TO_TAB[rail];
                if (tgt > tabs) continue;
                *(volatile uint8_t *)(menu + 0x1d8u) = 0u;
                if (set_selected_index(root, tgt) == 1) {
                    sync_refresh_full(menu);
                    s->hidden_menu = 0u; s->need_rehide = 1u;
                    a7c2_hide_old_menu(s, menu, 1);
                    s->vpg = 1u; s->ui_sel = 0u;
                    if (tgt == 7u) s->sfx_dirty = 1u;
                    s->last_tab = 0u; s->last_page = 0u; s->last_row = 0u;
                    s->last_mode = 0u;
                    s->cooldown_until = now + 20u;
                    switched = 1;
                    break;
                }
            }
            a7c2_trace_ev(s, "FNKEY", tab_sel);
            if (switched) return;
        }
        /* v23：非插件页上的快捷 Fn 面板也支持硬件方向 + OK 操作 */
        if (!handled && s->fn_open && tab_sel != 7u && (pv != 0 || ph != 0 || pok)) {
            if (pv != 0) {
                int ns = (int)s->ui_sel + (int)pv;
                while (ns < 0) ns += 6;
                while (ns >= 6) ns -= 6;
                s->ui_sel = (uint32_t)ns;
                need_redraw = 1;
            } else if (ph != 0) {
                s->fn_open = 0u;
                s->last_mode = 0u;
                need_redraw = 1;
            } else if (pok) {
                unsigned fr = s->ui_sel;
                if (fr > 5u) fr = 5u;
                fn_act(s, fr, now);
                need_redraw = 1;
            }
            handled = 1;
        }
        if (!handled && tab_sel == 7u) {
            int kr = ui_keys(s, ph, pv, pok);
            a7c2_trace_ev(s, "UK", ((pv & 0xff) << 16) | ((s->vpg & 0xf) << 12) | ((s->focus_col & 0xf) << 8) | (kr & 0xff));
            if (kr == 2) {
                a7c2_set_visible(s, 0u, 0);
                push_key_native(s, KEY_MENU_PRESS);
                s->cooldown_until = now + 25u;
                return;
            }
            if (kr > 0) { handled = 1; need_redraw = 1; }
            else if (kr < 0) handled = 1;
        }
        if (!handled) {
        if (ph < 0) {
            if (s->focus_col > 0) { s->focus_col--; need_redraw = 1; }
        } else if (ph > 0) {
            if (s->focus_col < 2) { s->focus_col++; need_redraw = 1; }
            else pok = 1u;
        }
        if (pv != 0) {
            if (s->focus_col == 0) {
                int32_t r = (int32_t)tab_to_rail(tab_sel) + pv;
                while (r < 0) r += A7C2_MAX_TABS;
                while (r >= A7C2_MAX_TABS) r -= A7C2_MAX_TABS;
                unsigned tgt = RAIL_TO_TAB[r];
                if (tgt <= tabs) {
                    *(volatile uint8_t *)(menu + 0x1d8u) = 0u;
                    if (set_selected_index(root, tgt) == 1) {
                        sync_refresh_full(menu);
                        s->hidden_menu = 0u; s->need_rehide = 1u;
                        a7c2_hide_old_menu(s, menu, 1);
                        if (tgt == 7u) { s->vpg = 1u; s->ui_sel = 0u; }
                        s->last_tab = 0u;
                    }
                }
            } else if (s->focus_col == 1) {
                int32_t np = (int32_t)page_sel + pv;
                if (np < 1) np = (int32_t)pages;
                if (np > (int32_t)pages) np = 1;
                if ((unsigned)np != page_sel && set_selected_index(tab_node, (unsigned)np) == 1) {
                    sync_refresh_full(menu);
                    s->hidden_menu = 0u; a7c2_hide_old_menu(s, menu, 1);
                    s->last_page = 0u;
                }
            } else {
                int32_t nr = (int32_t)row_sel + pv;
                if (nr < 1) nr = (int32_t)rows;
                if (nr > (int32_t)rows) nr = 1;
                if ((unsigned)nr != row_sel && set_selected_index(page_node, (unsigned)nr) == 1) {
                    sync_refresh_rows(menu);
                    s->hidden_menu = 0u; a7c2_hide_old_menu(s, menu, 1);
                    s->last_row = 0u;
                }
            }
        }
        if (pok) {
            if (s->focus_col < 2) {
                s->focus_col++;
                need_redraw = 1;
            } else {
                uint32_t btn = menu + 0x9350u + (row_sel > 0u ? (row_sel - 1u) : 0u) * 0x1118u;
                s->sub_orig_val = ((get_u32_fn)FN_LABEL_GET_RESID)((void *)(btn + 0xb60u));
                s->sub_orig_name0 = ((get_u32_fn)FN_LABEL_GET_RESID)((void *)(menu + 0x9350u + 0x7c8u));
                s->sub_pressed_rid = ((get_u32_fn)FN_LABEL_GET_RESID)((void *)(btn + 0x7c8u));
                s->sub_enter_node = 0u;
                { uint32_t rn = 0u; if (page_node && indexed_child(page_node, row_sel, &rn) == 1) s->sub_enter_node = rn; }
                s->sub_enter_ms = now;
                s->notice_until = 0u;
                s->last_row = row_sel;
                s->in_sub = 1; /* Stay visible for 70ms: zero flash if popup! */
                push_key_native(s, KEY_ENTER_PRESS);
                if (tab_sel == 7u && page_sel == 1u && s->sc_row && row_sel == s->sc_row) {
                    /* 只对「屏幕校色」这一行：它的面板是原生菜单的子层，
                     * 我们必须立刻收起自己的覆盖层，否则下一次绘制/移动原生菜单会把它顶掉。
                     * 其他插件行不做任何特殊处理（保持原行为）。*/
                    s->in_sub = 2;
                    s->sub_resume_ms = 0u;
                    a7c2_set_visible(s, 0u, 0);
                }
                return;
            }
        }
           }
    }

    if (mode != s->last_mode || tab_sel != s->last_tab || page_sel != s->last_page ||
        row_sel != s->last_row || pages != s->last_pages_cnt || rows != s->last_rows_cnt ||
        pop_top != s->last_pop_top || pop_sel != s->last_pop_sel || pop_tot != s->last_pop_tot ||
        s->focus_col != s->last_focus_col) {
        if (tab_sel != s->last_tab) {
            s->page_scroll = 0;
            if (tab_sel != 7u) s->vpg = 1u;
            else { s->vpg = 1u; s->ui_sel = 0u; s->sfx_dirty = 1u; }
        }
        a7c2_sync_page_scroll(s, page_sel, pages);
        s->last_mode = mode;
        s->last_tab = tab_sel;
        s->last_page = page_sel;
        s->last_row = row_sel;
        s->last_pages_cnt = pages;
        s->last_rows_cnt = rows;
        s->last_pop_top = pop_top;
        s->last_pop_sel = pop_sel;
        s->last_pop_tot = pop_tot;
        s->last_focus_col = s->focus_col;
        need_redraw = 1;
        if (s->layer) ((unary_fn)FN_LAYER_MOVE_LAST)(s->layer);
    }

    /* v31：去掉 20~30ms 冷却期对触摸轮询/补刷的整段封锁。
     * 旧逻辑冷却期内直接 return，快速连点、滑动起步和抬手后的下一次点击都被硬生生吞掉，
     * 手感发木。触摸状态机本身已有 touching/pressed_hit/touch_cancelled 去重。*/
    s->cooldown_until = 0u;

    /* ---- 触摸确认后的补刷：逼原生重建该行标签 ----
     * 触摸投合成 ENTER 后，数据层变了但原生不重建行标签，导致那一格显示不更新；
     * 硬件键会让原生重建，所以“移开选中行再移回来”应该能骗到它。*/
    if (s->mv_at_ms && (int32_t)(now - s->mv_at_ms) >= 0) {
        uint32_t mode2 = mref_mode();
        s->mv_at_ms = 0u;
        a7c2_trace_ev(s, "MV", (mode2 << 16) | (s->mv_row & 0xff));
        if (mode2 == 1u && rows >= 2u && !s->in_sub) {
            unsigned r = s->mv_row;
            if (r >= rows) r = rows - 1u;
            if (rows >= 2u) {
                unsigned other = (r + 1u < rows) ? (r + 1u) : (r - 1u);
                if (other != r) {
                    if (set_selected_index(page_node, other + 1u) == 1) sync_refresh_rows(menu);
                    if (set_selected_index(page_node, r + 1u) == 1) sync_refresh_rows(menu);
                    need_redraw = 1;
                }
            }
        } else if (mode2 == 2u) {
            push_key_native(s, KEY_ENTER_REL);
            need_redraw = 1;
        }
    }

    /* ---- 2. Always-Active Touchscreen ---- */
    short x = 32767, y = 32767;
    ((mouse_pos_fn)FN_WS_MOUSE_POS)(s->system, 0u, &x, &y);
    int state = ((mouse_state_fn)FN_WS_MOUSE_STATE)(s->system, 0u, 0u);

    if (state == 5) {
        s->last_touch_state = 5u;
        if (x >= 0 && x < 640 && y >= 0 && y < 480) {
            if (tab_sel == 7u && s->shown_vpg >= 2u && s->shown_vpg <= 5u) s->vpg = s->shown_vpg;
            int hit = a7c2_hit_test((int)x, (int)y);
            if (!s->touching) {
                s->touching = 1u;
                s->touch_hit = hit;
                s->touch_cancelled = (hit == HIT_NONE) ? 1u : 0u;
                s->drag_mode = 0u;
                s->drag_x0 = (int32_t)x;
                s->drag_y0 = (int32_t)y;
                s->drag_last_y = (int32_t)y;
                s->drag_accum = 0;
                /* v5：对焦包围页数值行（0..3）→ 横向滑杆调参 */
                if (!s->fn_open && mode == 1u && tab_sel == 7u && s->vpg == 3u &&
                    hit >= HIT_ROW_BASE && hit < HIT_ROW_BASE + 4) {
                    s->drag_mode = 3u;
                    s->drag_row = (uint32_t)(hit - HIT_ROW_BASE);
                    s->ui_sel = s->drag_row;
                    s->focus_col = 2;
                    s->touch_cancelled = 1u;
                    s->pressed_hit = hit;
                    (void)apply_slider(s, s->drag_row, (int)x);
                    s->drag_draw_ms = now;
                    need_redraw = 1;
                }
                /* Instant zero-latency category switch on finger-down for Col 1 icons! */
                if (!s->fn_open && mode == 1u && hit >= HIT_TAB_BASE && hit < HIT_TAB_BASE + A7C2_MAX_TABS) {
                    unsigned tgt = RAIL_TO_TAB[hit - HIT_TAB_BASE];
                    s->touch_cancelled = 1u;
                    if (tgt <= tabs) {
                        s->focus_col = 1;
                        if (tgt != tab_sel || rd8(menu, 0x1d8u)) {
                            *(volatile uint8_t *)(menu + 0x1d8u) = 0u;
                            if (tgt == tab_sel || set_selected_index(root, tgt) == 1) {
                                sync_refresh_full(menu);
                                s->hidden_menu = 0u; s->need_rehide = 1u;
                                a7c2_hide_old_menu(s, menu, 1);
                            }
                        }
                        s->page_scroll = 0;
                        s->last_tab = 0u;
                        if (tgt == 7u) { s->vpg = 1u; s->ui_sel = 0u; s->sfx_dirty = 1u; }
                        return;
                    }
                }
                /* v22: 插件页的 4 个虚拟页签在手指按下瞬间就切换（不等抬起），
                 * 触控更跟手，也避免抬起事件丢失导致“点了没反应”。*/
                if (!s->fn_open && mode == 1u && tab_sel == 7u &&
                    hit >= HIT_PAGE_BASE && hit < HIT_PAGE_BASE + A7C2_PAGE_ROWS) {
                    int pidx = s->page_scroll + (hit - HIT_PAGE_BASE);
                    s->touch_cancelled = 1u;
                    s->pressed_hit = HIT_NONE;
                    if (pidx >= 0 && pidx < (int)VPG_N) {
                        s->vpg = VPG_PAGES[pidx];
                        if (s->vpg == 2u) sfx_refresh(s);
                        s->ui_sel = 0u;
                        s->focus_col = 1;
                        s->last_mode = 0u;
                        s->need_rehide = 1u;
                        s->cooldown_until = now + 25u;
                        a7c2_draw(s, mode, menu, root, tab_sel, page_sel, pages, row_sel, rows);
                    }
                    return;
                }
                if (s->pressed_hit != hit) { s->pressed_hit = hit; need_redraw = 1; }
            } else if (s->drag_mode == 3u) {
                /* v5：滑杆拖动中；v31：只在数值变化且距上次重绘 >=30ms 时刷新，避免 125Hz 全量重绘拖垮交互 */
                s->drag_x0 = (int32_t)x;
                int ch = apply_slider(s, s->drag_row, (int)x);
                if (ch && (uint32_t)(now - s->drag_draw_ms) >= 30u) {
                    s->drag_draw_ms = now;
                    need_redraw = 1;
                }
            } else if (s->drag_mode == 4u) {
                /* v5：已判定为滑动（Fn 开关），吃掉后续移动 */
            } else if (mode == 1u && tab_sel != 7u && s->touch_hit >= HIT_PAGE_BASE && s->touch_hit < HIT_PAGE_BASE + A7C2_PAGE_ROWS) {
                int32_t total_dy = (int32_t)y - s->drag_y0;
                if (!s->drag_mode && (total_dy >= 12 || total_dy <= -12)) {
                    s->drag_mode = 1u; s->touch_cancelled = 1u; s->pressed_hit = HIT_NONE; need_redraw = 1;
                }
                if (s->drag_mode == 1u) {
                    int32_t step_dy = (int32_t)y - s->drag_last_y;
                    s->drag_last_y = (int32_t)y;
                    s->drag_accum += step_dy;
                    int32_t max_top = ((int32_t)pages > A7C2_PAGE_ROWS) ? ((int32_t)pages - A7C2_PAGE_ROWS) : 0;
                    while (s->drag_accum <= -26) {
                        s->drag_accum += 26;
                        if (s->page_scroll < max_top) { s->page_scroll++; need_redraw = 1; }
                    }
                    while (s->drag_accum >= 26) {
                        s->drag_accum -= 26;
                        if (s->page_scroll > 0) { s->page_scroll--; need_redraw = 1; }
                    }
                }
            } else if (mode == 2u && s->touch_hit >= HIT_ROW_BASE && s->touch_hit < HIT_ROW_BASE + A7C2_SET_ROWS) {
                int32_t total_dy = (int32_t)y - s->drag_y0;
                if (!s->drag_mode && (total_dy >= 12 || total_dy <= -12)) {
                    s->drag_mode = 2u; s->touch_cancelled = 1u; s->pressed_hit = HIT_NONE; need_redraw = 1;
                }
                if (s->drag_mode == 2u) {
                    void (*popup_up)(uint32_t) = (void *)MT_POPUP_UP;
                    void (*popup_down)(uint32_t) = (void *)MT_POPUP_DOWN;
                    int32_t step_dy = (int32_t)y - s->drag_last_y;
                    s->drag_last_y = (int32_t)y;
                    s->drag_accum += step_dy;
                    while (s->drag_accum <= -26) { s->drag_accum += 26; popup_down(menu); need_redraw = 1; }
                    while (s->drag_accum >= 26)  { s->drag_accum -= 26; popup_up(menu); need_redraw = 1; }
                    uint32_t view = find_setting_menu_view(menu);
                    if (view) *(volatile uint32_t *)(view + 0x16cu) = rd32(menu, 0x1fcu);
                }
            } else {
                int32_t dx = (int32_t)x - s->drag_x0;
                int32_t dy = (int32_t)y - s->drag_y0;
                /* v22：只在右侧内容区起手的横扫才触发快捷 Fn 面板，避免划到页签/左侧栏误开；
                 * 点击容差从 20px 放宽到 42px，手指轻微抖动不再把点击取消（触屏“点了没反应”）。*/
                if (s->drag_x0 >= 295 && s->drag_mode == 0u &&
                    (dx >= 52 || dx <= -52) && dy <= 32 && dy >= -32) {
                    s->touch_cancelled = 1u;
                    s->pressed_hit = HIT_NONE;
                    s->fn_open = s->fn_open ? 0u : 1u;
                    if (s->fn_open) s->ui_sel = 0u;
                    s->last_mode = 0u;
                    s->drag_mode = 4u;
                    need_redraw = 1;
                } else if (dx > 42 || dx < -42 || dy > 42 || dy < -42) {
                    s->touch_cancelled = 1u;
                    if (s->pressed_hit != HIT_NONE) { s->pressed_hit = HIT_NONE; need_redraw = 1; }
                }
            }
        }
    } else if (s->touching) {
        s->last_touch_state = (uint32_t)state;
        uint32_t was_dm = s->drag_mode;
        s->drag_mode = 0u;
        int hit = s->touch_hit;
        uint32_t cancelled = s->touch_cancelled;
        s->touching = 0u;
        s->touch_hit = HIT_NONE;
        if (s->pressed_hit != HIT_NONE) { s->pressed_hit = HIT_NONE; need_redraw = 1; }
        if (was_dm == 3u) {
            /* v31：松手时按最后位置补一次最终值并刷新，保证结尾不丢格 */
            (void)apply_slider(s, s->drag_row, s->drag_x0);
            need_redraw = 1;
        }

        if (!cancelled && hit != HIT_NONE) {
            if (mode == 2u) {
                uint32_t popup = menu + 0xfb20u;
                uint32_t view = find_setting_menu_view(menu);
                if (hit == HIT_BTN_CLASSIC || hit == HIT_BTN_CLOSE || hit < HIT_ROW_BASE) {
                    if (view) push_key_native(s, KEY_MENU_PRESS);
                    else ((void (*)(uint32_t))MT_POPUP_CANCEL)(menu);
                    s->cooldown_until = now + 25u;
                    return;
                } else if (hit >= HIT_ROW_BASE && hit < HIT_ROW_BASE + A7C2_SET_ROWS) {
                    unsigned r = (unsigned)(hit - HIT_ROW_BASE);
                    unsigned vis_cnt = rd8(popup, 0x6480u);
                    unsigned top = rd8(popup, 0x648cu);
                    if (r < vis_cnt && top + r < pop_tot) {
                        a7c2_confirm_popup_option(s, menu, r);
                        s->cooldown_until = now + 25u;
                        return;
                    }
                }
            } else {
                if (hit == HIT_BTN_FN) {
                    s->fn_open = s->fn_open ? 0u : 1u;
                    s->ui_sel = 0u;
                    s->last_mode = 0u;
                    s->need_rehide = 1u;
                    s->cooldown_until = now + 25u;
                    a7c2_draw(s, mode, menu, root, tab_sel, page_sel, pages, row_sel, rows);
                    return;
                }
                if (s->fn_open) {
                    /* v23：快捷 Fn 面板里的点击（0=4K超采 1=1080超采 2=OpenGate 4K 3=OpenGate 1080p 4=对焦包围 5=返回） */
                    if (hit >= HIT_ROW_BASE && hit < HIT_ROW_BASE + 6) {
                        unsigned fr = (unsigned)(hit - HIT_ROW_BASE);
                        s->ui_sel = fr;
                        fn_act(s, fr, now);
                        if (s->bk_run && !s->visible) return;   /* 对焦包围：bk_start 已收起菜单 */
                    } else {
                        s->fn_open = 0u;   /* 点面板外 = 关闭 Fn */
                        s->last_mode = 0u;
                    }
                    s->cooldown_until = now + 25u;
                    a7c2_draw(s, mode, menu, root, tab_sel, page_sel, pages, row_sel, rows);
                    return;
                }
                if (hit == HIT_BTN_CLASSIC) {
                    s->classic_bypass = 1;
                    a7c2_hide_old_menu(s, 0u, 0);
                    a7c2_set_visible(s, 0u, 0);
                    return;
                } else if (hit == HIT_BTN_CLOSE) {
                    a7c2_set_visible(s, 0u, 0);
                    push_key_native(s, KEY_MENU_PRESS);
                    s->cooldown_until = now + 30u;
                    return;
                } else if (hit >= HIT_TAB_BASE && hit < HIT_TAB_BASE + A7C2_MAX_TABS) {
                    unsigned tgt = RAIL_TO_TAB[hit - HIT_TAB_BASE];
                    if (tgt <= tabs) {
                        s->focus_col = 1;
                        if (tgt != tab_sel || rd8(menu, 0x1d8u)) {
                            *(volatile uint8_t *)(menu + 0x1d8u) = 0u;
                            if (tgt == tab_sel || set_selected_index(root, tgt) == 1) {
                                sync_refresh_full(menu);
                                s->hidden_menu = 0u; s->need_rehide = 1u;
                                a7c2_hide_old_menu(s, menu, 1);
                            }
                        }
                        s->page_scroll = 0;
                        s->last_tab = 0u;
                        if (tgt == 7u) { s->vpg = 1u; s->ui_sel = 0u; s->sfx_dirty = 1u; }
                        return;
                    }
                } else if (hit >= HIT_PAGE_BASE && hit < HIT_PAGE_BASE + A7C2_PAGE_ROWS) {
                    int pidx = s->page_scroll + (hit - HIT_PAGE_BASE);
                    if (tab_sel == 7u) {
                        /* 插件页：1 插件 / 2 快门音 / 3 对焦包围 */
                        if (pidx >= 0 && pidx < (int)VPG_N) {
                            s->vpg = VPG_PAGES[pidx];
                            s->ui_sel = 0u;
                            s->focus_col = 1;      /* v22：点页签只切页，不把焦点直接放到第 1 行（防误触执行） */
                            if (s->vpg == 2u) sfx_refresh(s);
                            s->last_mode = 0u;
                            s->need_rehide = 1u;
                            s->cooldown_until = now + 25u;
                            a7c2_draw(s, mode, menu, root, tab_sel, page_sel, pages, row_sel, rows);
                        }
                        return;
                    }
                    if (pidx >= 0 && (uint32_t)pidx < pages) {
                        s->focus_col = 2;
                        unsigned tgt_p = (unsigned)pidx + 1u;
                        if (tgt_p != page_sel) {
                            if (set_selected_index(tab_node, tgt_p) == 1) {
                                sync_refresh_full(menu);
                                s->hidden_menu = 0u; a7c2_hide_old_menu(s, menu, 1);
                                s->last_page = 0u;
                            }
                        } else {
                            need_redraw = 1;
                        }
                    }
                } else if (hit >= HIT_ROW_BASE && hit < HIT_ROW_BASE + A7C2_SET_ROWS) {
                    unsigned r = (unsigned)(hit - HIT_ROW_BASE);
                    /* ---- 插件页：2/3 页全本地处理；第 1 页只有我们自己的行需拦 ---- */
                    if (tab_sel == 7u) {
                        uint32_t pg = s->vpg;
                        /* v22：以屏幕上实际画出的页为准。即使 vpg 在刷新瞬间被重置成 1，
                         * 也不会把 OpenGate 点击丢给原生第 1 页（以前会打开 LookPicker 等）。*/
                        if (s->shown_vpg >= 2u && s->shown_vpg <= 5u) {
                            pg = s->shown_vpg;
                            s->vpg = pg;
                        }
                        if (pg == 2u) {
                            s->need_rehide = 1u;
                            if (r == 0u) sfx_toggle();
                            else if (r == 1u) { sfx_cycle(); sfx_reload_now(); }
                            else if (r == 2u) { int v = sfx_get_vol(); sfx_set_vol(v >= 2 ? 0 : v + 1); }
                            else if (r == 3u) s->vpg = 1u;
                            sfx_refresh(s);
                            s->last_mode = 0u;
                            need_redraw = 1;
                            s->cooldown_until = now + 25u;
                            a7c2_draw(s, mode, menu, root, tab_sel, page_sel, pages, row_sel, rows);
                            return;
                        }
                        if (pg == 3u) {
                            s->need_rehide = 1u;
                            a7c2_trace_ev(s, "BT3ROW", r);
                            if (r == 0u) { s->bkt_n = bk_next_n(s->bkt_n); }
                            else if (r == 1u) { s->bkt_step++; if (s->bkt_step > 7u) s->bkt_step = 1u; }
                            else if (r == 2u) {
                                if (s->bkt_wait >= 2500u) s->bkt_wait = 800u;
                                else if (s->bkt_wait == 800u) s->bkt_wait = 1200u;
                                else if (s->bkt_wait == 1200u) s->bkt_wait = 1500u;
                                else if (s->bkt_wait == 1500u) s->bkt_wait = 2000u;
                                else s->bkt_wait = 2500u;
                            } else if (r == 3u) {
                                if (s->bkt_delay >= 8000u) s->bkt_delay = 3000u;
                                else if (s->bkt_delay == 3000u) s->bkt_delay = 5000u;
                                else s->bkt_delay = 8000u;
                            } else if (r == 4u) {
                                /* 触摸走不通时最稳的办法：模拟一次"选中第5行 + 按下 OK"，
                                 * 复用按键那条已经验证可用的执行路径。*/
                                a7c2_trace_ev(s, "BTKTOUCH", now);
                                s->ui_sel = 4u;
                                s->focus_col = 2;
                                s->pending_ok = 1u;
                                return;
                            } else if (r == 5u) s->vpg = 1u;
                            s->last_mode = 0u;
                            need_redraw = 1;
                            s->cooldown_until = now + 25u;
                            a7c2_draw(s, mode, menu, root, tab_sel, page_sel, pages, row_sel, rows);
                            return;
                        }
                        if (pg == 4u) {
                            s->need_rehide = 1u;
                            if (r == 0u) hr_apply_4k(hr_state_4k() != 1);
                            else if (r == 1u) hr_hd_toggle_s(s);
                            else if (r == 2u) cine_cycle_mode(s);
                            else if (r == 3u) cine_cycle_tier(s);
                            else if (r == 4u) cine_cycle_gop(s);
                            else if (r == 5u) s->vpg = 1u;
                            s->last_mode = 0u;
                            need_redraw = 1;
                            s->cooldown_until = now + 25u;
                            a7c2_draw(s, mode, menu, root, tab_sel, page_sel, pages, row_sel, rows);
                            return;
                        }
                        if (pg == 5u) {
                            s->need_rehide = 1u;
                            if (r == 0u) dcv_toggle(s);
                            else if (r == 1u) nr_toggle(s);
                            else if (r == 2u) k6_toggle(s);
                            else if (r == 3u) og_toggle(s, now_ms(), 1u);
                            else if (r == 4u) og_toggle(s, now_ms(), 2u);
                            else if (r == 5u) s->vpg = 1u;
                            s->last_mode = 0u;
                            need_redraw = 1;
                            s->cooldown_until = now + 25u;
                            a7c2_draw(s, mode, menu, root, tab_sel, page_sel, pages, row_sel, rows);
                            return;
                        }
                        if (pg >= 2u) { need_redraw = 1; return; }   /* 虚拟页兜底：绝不透传到原生行 */
                        if (s->shown_vpg >= 2u && s->shown_vpg <= 5u) { need_redraw = 1; return; } /* 屏幕仍是虚拟页：绝不透传 */
                        if (r >= rows) { need_redraw = 1; return; }   /* 第 1 页：不碰不存在的行 */
                    }
                    /* （已删）曾在 tab7 第 1 页把 r==5 当“返回第1页”吃掉 → 第 6 行触摸失灵
                     * （4K超采、遮罩选项都中过招）。第 1 页的 6 行都应正常进原生行处理。 */
                    if (tab_sel == 7u) {
                        if (r >= rows) { need_redraw = 1; return; }
                    }
                    s->focus_col = 2;
                    if (r + 1u != row_sel) {
                        if (set_selected_index(page_node, r + 1u) == 1) sync_refresh_rows(menu);
                    }
                    uint32_t btn = menu + 0x9350u + r * 0x1118u;
                    s->sub_orig_val = ((get_u32_fn)FN_LABEL_GET_RESID)((void *)(btn + 0xb60u));
                    s->sub_orig_name0 = ((get_u32_fn)FN_LABEL_GET_RESID)((void *)(menu + 0x9350u + 0x7c8u));
                    s->sub_pressed_rid = ((get_u32_fn)FN_LABEL_GET_RESID)((void *)(btn + 0x7c8u));
                    s->sub_enter_node = 0u;
                    { uint32_t rn = 0u; if (page_node && indexed_child(page_node, r + 1u, &rn) == 1) s->sub_enter_node = rn; }
                    s->sub_enter_ms = now;
                    s->notice_until = 0u;
                    s->last_row = r + 1u;
                    s->mv_row = r;
                    s->mv_at_ms = (mref_mode() ? (now + 600u) : 0u);   /* 触摸确认后补一次刷 */
                    s->in_sub = 1; /* Stay visible for 70ms: zero flash if popup! */
                    push_key_native(s, KEY_ENTER_PRESS);
                    if (tab_sel == 7u && page_sel == 1u && s->sc_row && (r + 1u) == s->sc_row) {
                        /* 屏幕校色这一行：让出屏幕，把面板交给它（实测唯一稳定的做法）*/
                        s->in_sub = 2;
                        s->sub_resume_ms = 0u;
                        a7c2_hide_old_menu(s, 0u, 0);
                        a7c2_set_visible(s, 0u, 0);
                    }
                    return;
                }
            }
        }
    } else {
        s->last_touch_state = (uint32_t)state;
    }

    /* v24：底部二级页提示到期后自动恢复 Fn 提示文字 */
    if (s->notice_until && (int32_t)(now - s->notice_until) >= 0) {
        s->notice_until = 0u;
        need_redraw = 1;
    }

    if (s->sub_redraw_until && (int32_t)(now - s->sub_redraw_until) < 0) need_redraw = 1;
    if (need_redraw) {
        a7c2_draw(s, mode, menu, root, tab_sel, page_sel, pages, row_sel, rows);
    }
}

static void a7c2_destroy_layer(void *sys, uint32_t id) {
    if (!sys || !id) return;
    if (((create_layer_fn)FN_WS_GET_LAYER)(sys, (const uint32_t *)&id)) {
        ((create_layer_fn)FN_WS_DESTROY_LAYER)(sys, (const uint32_t *)&id);
    }
}

static void a7c2_teardown(volatile struct a7c2_state *s) {
    if (!s->attached) return;
    a7c2_hide_old_menu(s, 0u, 0);
    a7c2_set_vis_flag(0);
    if (s->layer) ((bool_fn)FN_LAYER_SET_ACTIVE)(s->layer, 0);
    if (s->ticker_layer) ((bool_fn)FN_LAYER_SET_ACTIVE)(s->ticker_layer, 0);
    ((bool_fn)FN_WGT_SET_ANIMATE)((void *)s->ticker_buf, 0);
    for (int i = A7C2_NUM_LABELS - 1; i >= 0; i--) {
        ((unary_fn)FN_LABEL_DTOR)((void *)s->labels[i]);
    }
    for (int i = A7C2_NUM_PANELS - 1; i >= 0; i--) {
        ((unary_fn)FN_PANEL_DTOR)((void *)s->panels[i]);
    }
    if (s->orig_ticker_vptr) *(uintptr_t **)s->ticker_buf = (uintptr_t *)s->orig_ticker_vptr;
    ((unary_fn)FN_WIDGET_DTOR)((void *)s->ticker_buf);
    a7c2_destroy_layer(s->system, s->layer_id);
    a7c2_destroy_layer(s->system, s->ticker_layer_id);
    s->attached = 0;
    s->visible = 0;
    s->layer = 0;
    s->ticker_layer = 0;
}

int a7c2_life(int on) {
    volatile struct a7c2_state *s = A7C2_STATE;
    if (!on) {
        rec_limit_apply(0);
        lang_apply(0);
        if (s->magic == A7C2_MAGIC) {
            if (s->k6_on) { (void)k6_apply(0); s->k6_on = 0u; }
            if (s->dcv_on) { char o[3]; dcv_apply(0, o); s->dcv_on = 0u; }
            if (s->nr_active) { (void)nr_set(s, 0); s->nr_off = 0u; }
            s->og_on = 0u; /* v32: 禁用 OpenGate，卸载时不再调用热改还原 */
            s->og_arm_ms = 0u; s->og_err = 0u; s->og_guard_pa = 0u;
            s->og_pend_mode = 0u; s->og_mode = 0u; s->og_hd_n = 0u; s->og_hd_pair_n = 0u;
            s->og_req = 0u; s->og_req_mode = 0u;
            a7c2_teardown(s);
            s->magic = 0u;
        }
        return 0;
    }

    if (s->magic == A7C2_MAGIC && s->attached) return 0;
    rec_limit_apply(1);
    lang_apply(1);
    /* v24：纯 SD 启动时 /tmp/jiritsu 可能不存在；trace/快门音/去拜耳/对焦包围都依赖它 */
    (void)sc3(39, (long)"/tmp/jiritsu", 0777, 0);
    (void)sc3(39, (long)"/tmp/jiritsu/cine422", 0755, 0);

    a7c2_memset((void *)s, 0, sizeof(*s));
    void *sys = ((ws_inst_fn)FN_WS_GET_INSTANCE)();
    if ((uintptr_t)sys < 0x10000u) return -1;

    s->system = sys;
    s->tid = current_tid();
    s->focus_col = 1;
    s->pressed_hit = HIT_NONE;
    s->touch_hit = HIT_NONE;
    s->sfx_dirty = 1u;
    s->vpg = 1u;
    s->bkt_n = 15u;
    s->bkt_step = 2u;
    s->bkt_wait = 1500u;
    s->bkt_delay = 5000u;

    s->layer_id = ((id_fn)FN_ID_GEN)("A7C2_MENU_UI_V4");
    a7c2_destroy_layer(sys, s->layer_id);
    s->layer = ((create_layer_fn)FN_WS_CREATE_LAYER)(sys, (const uint32_t *)&s->layer_id);
    if (!s->layer) return -2;
    ((bool_fn)FN_LAYER_SET_ACTIVE)(s->layer, 0);
    ((bool_fn)FN_LAYER_SET_CLEAR)(s->layer, 1);

    for (int i = 0; i < A7C2_NUM_PANELS; i++) {
        init_panel((void *)s->panels[i], s->layer_id);
    }

    for (int i = 0; i < A7C2_NUM_LABELS; i++) {
        uint32_t ha = HALIGN_LEFT;
        if (i == LBL_TOP_CNT || (i >= LBL_ROW_VAL0 && i < LBL_ROW_VAL0 + A7C2_SET_ROWS)) {
            ha = HALIGN_RIGHT;
        } else if (i == LBL_BOT_CLASSIC || i == LBL_BOT_CLOSE || i == LBL_BOT_FN ||
                   (i >= LBL_PNUM0 && i < LBL_PNUM0 + A7C2_PAGE_ROWS)) {
            ha = HALIGN_CENTER;
        }
        init_label((void *)s->labels[i], s->layer_id, ha);
    }
    /* v31：新建控件后清空绘制缓存，确保首帧把全部属性/文本真正写给原生控件 */
    for (int i = 0; i < A7C2_NUM_PANELS; i++) {
        s->pnl_xy[i] = 0xffffffffu; s->pnl_wh[i] = 0xffffffffu;
        s->pnl_fill[i] = 0xffffffffu; s->pnl_edge[i] = 0xffffffffu; s->pnl_ew[i] = 0xffffffffu;
    }
    for (int i = 0; i < A7C2_NUM_LABELS; i++) {
        s->lbl_xy[i] = 0xffffffffu; s->lbl_szw[i] = 0xffffffffu; s->lbl_szh[i] = 0xffffffffu;
        s->lbl_scale[i] = 0xffffffffu; s->lbl_tint[i] = 0xffffffffu; s->lbl_txt_sig[i] = 0u;
    }
    s->last_var_ms = 0u;
    s->drag_draw_ms = 0u;

    a7c2_memset((void *)s->ticker_buf, 0, A7C2_PANEL_BYTES);
    ((ctor_fn)FN_WIDGET_CTOR)((void *)s->ticker_buf);
    uintptr_t *orig_vt = *(uintptr_t *const *)s->ticker_buf;
    if (!orig_vt || orig_vt[32] != (uintptr_t)FN_WGT_ON_ANIMATE) return -3;
    s->orig_ticker_vptr = (uintptr_t)orig_vt;
    a7c2_memcpy((void *)s->vtable, orig_vt - 2, sizeof(s->vtable));
    s->vtable[34] = (uintptr_t)a7c2_tick;
    *(uintptr_t **)s->ticker_buf = (uintptr_t *)s->vtable + 2;

    s->ticker_layer_id = ((id_fn)FN_ID_GEN)("A7C2_MENU_TICK_V4");
    a7c2_destroy_layer(sys, s->ticker_layer_id);
    s->ticker_layer = ((create_layer_fn)FN_WS_CREATE_LAYER)(sys, (const uint32_t *)&s->ticker_layer_id);
    if (!s->ticker_layer) return -4;
    ((bool_fn)FN_LAYER_SET_CLEAR)(s->ticker_layer, 0);
    ((layer_id_fn)FN_WIDGET_SET_LAYER)((void *)s->ticker_buf, (const uint32_t *)&s->ticker_layer_id);
    ((bool_fn)FN_LAYER_SET_ACTIVE)(s->ticker_layer, 1);

    s->attached = 1;
    s->magic = A7C2_MAGIC;
    ((bool_fn)FN_WGT_SET_ANIMATE)((void *)s->ticker_buf, 1);
    return 0;
}
