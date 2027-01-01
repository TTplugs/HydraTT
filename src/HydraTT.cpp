#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "lv2/atom/atom.h"
#include "lv2/atom/util.h"
#include "lv2/midi/midi.h"
#include "lv2/core/lv2.h"

static const char* kUri = "urn:asier:lv2:hydratt";

enum PortIndex : uint32_t {
  MIDI_IN = 0,
  OUT_L,
  OUT_R,
  OSC1_WAVE,
  OSC1_SHAPE,
  OSC1_PW,
  OSC1_OCT,
  OSC1_SEMI,
  OSC1_DETUNE,
  OSC2_WAVE,
  OSC2_LEVEL,
  OSC2_OCT,
  OSC2_SEMI,
  OSC2_DETUNE,
  OSC_SYNC,
  FM_AMOUNT,
  SUB_LEVEL,
  NOISE_LEVEL,
  MIX_BALANCE,
  FILTER_MODE,
  FILTER_CUTOFF,
  FILTER_RESONANCE,
  FILTER_ENV_AMT,
  ENV_ATTACK,
  ENV_DECAY,
  ENV_SUSTAIN,
  ENV_RELEASE,
  LFO_RATE,
  LFO_DEPTH,
  VELOCITY_AMT,
  DRIVE,
  GLIDE_MS
};

enum ParamIndex : uint32_t {
  P_OSC1_WAVE = 0,
  P_OSC1_SHAPE,
  P_OSC1_PW,
  P_OSC1_OCT,
  P_OSC1_SEMI,
  P_OSC1_DETUNE,
  P_OSC2_WAVE,
  P_OSC2_LEVEL,
  P_OSC2_OCT,
  P_OSC2_SEMI,
  P_OSC2_DETUNE,
  P_OSC_SYNC,
  P_FM_AMOUNT,
  P_SUB_LEVEL,
  P_NOISE_LEVEL,
  P_MIX_BALANCE,
  P_FILTER_MODE,
  P_FILTER_CUTOFF,
  P_FILTER_RESONANCE,
  P_FILTER_ENV_AMT,
  P_ENV_ATTACK,
  P_ENV_DECAY,
  P_ENV_SUSTAIN,
  P_ENV_RELEASE,
  P_LFO_RATE,
  P_LFO_DEPTH,
  P_VELOCITY_AMT,
  P_DRIVE,
  P_GLIDE_MS,
  kParamCount
};

struct ParamDef {
  float def;
  float min;
  float max;
};

static const ParamDef kParamDefs[kParamCount] = {
    {0.0f, 0.0f, 4.0f},        // OSC1_Wave
    {0.35f, 0.0f, 1.0f},       // OSC1_Shape
    {0.50f, 0.05f, 0.95f},     // OSC1_PW
    {0.0f, -2.0f, 2.0f},       // OSC1_Oct
    {0.0f, -12.0f, 12.0f},     // OSC1_Semi
    {0.0f, -50.0f, 50.0f},     // OSC1_Detune
    {4.0f, 0.0f, 4.0f},        // OSC2_Wave
    {0.80f, 0.0f, 1.0f},       // OSC2_Level
    {0.0f, -2.0f, 2.0f},       // OSC2_Oct
    {0.0f, -12.0f, 12.0f},     // OSC2_Semi
    {0.0f, -50.0f, 50.0f},     // OSC2_Detune
    {0.0f, 0.0f, 1.0f},        // OSC_Sync
    {0.20f, 0.0f, 1.0f},       // FM_Amount
    {0.20f, 0.0f, 1.0f},       // SUB_Level
    {0.03f, 0.0f, 1.0f},       // NOISE_Level
    {0.0f, -1.0f, 1.0f},       // MIX_Balance
    {0.0f, 0.0f, 2.0f},        // FILTER_Mode
    {9500.0f, 20.0f, 20000.0f},  // FILTER_Cutoff
    {0.22f, 0.0f, 1.0f},       // FILTER_Resonance
    {26.0f, -48.0f, 48.0f},    // FILTER_EnvAmt
    {3.0f, 0.5f, 5000.0f},     // ENV_Attack
    {520.0f, 1.0f, 8000.0f},   // ENV_Decay
    {0.72f, 0.0f, 1.0f},       // ENV_Sustain
    {950.0f, 1.0f, 12000.0f},  // ENV_Release
    {2.40f, 0.05f, 40.0f},     // LFO_Rate
    {0.28f, 0.0f, 1.0f},       // LFO_Depth
    {0.70f, 0.0f, 1.0f},       // Velocity_Amount
    {0.16f, 0.0f, 1.0f},       // Drive
    {0.0f, 0.0f, 500.0f}       // Glide_ms
};

static const uint8_t kDiscreteParam[kParamCount] = {
    1,  // OSC1_WAVE
    0,  // OSC1_SHAPE
    0,  // OSC1_PW
    1,  // OSC1_OCT
    1,  // OSC1_SEMI
    0,  // OSC1_DETUNE
    1,  // OSC2_WAVE
    0,  // OSC2_LEVEL
    1,  // OSC2_OCT
    1,  // OSC2_SEMI
    0,  // OSC2_DETUNE
    1,  // OSC_SYNC
    0,  // FM_AMOUNT
    0,  // SUB_LEVEL
    0,  // NOISE_LEVEL
    0,  // MIX_BALANCE
    1,  // FILTER_MODE
    0,  // FILTER_CUTOFF
    0,  // FILTER_RESONANCE
    0,  // FILTER_ENV_AMT
    0,  // ENV_ATTACK
    0,  // ENV_DECAY
    0,  // ENV_SUSTAIN
    0,  // ENV_RELEASE
    0,  // LFO_RATE
    0,  // LFO_DEPTH
    0,  // VELOCITY_AMT
    0,  // DRIVE
    0   // GLIDE_MS
};

enum EnvStage : int32_t {
  ENV_IDLE = 0,
  ENV_ATTACK_STAGE,
  ENV_DECAY_STAGE,
  ENV_SUSTAIN_STAGE,
  ENV_RELEASE_STAGE
};

struct Voice {
  float osc1_phase;
  float osc2_phase;
  float sub_phase;
  float env;
  float velocity_gain;
  float note_hz_target;
  float note_hz_current;
  float svf_lp;
  float svf_bp;
  uint32_t rng;
  uint8_t active_note;
  int32_t stage;
  uint64_t age;
  float last_fm;
};

struct Plugin {
  float sr;
  float* out_l;
  float* out_r;
  const LV2_Atom_Sequence* midi_in;
  const float* controls[kParamCount];
  float smooth[kParamCount];

  Voice voices[128]; // One retriggerable slot per MIDI key, shared across channels.
  uint8_t held[128], velocity[128];
  int count, limit;
  uint64_t serial;
  float lfo_phase, pitch_bend;
  uint32_t midi_type;
  const float *legato, *poly, *tables, *morph;
  float blend;
  float bank[9][1025];
};

static constexpr float kPi = 3.14159265358979323846f;
static constexpr float kTwoPi = 6.28318530717958647692f;
static constexpr float kRefSampleRate = 48000.0f;
static constexpr float kMinCutoff = 20.0f;
static constexpr float kNyquistSafety = 0.45f;

static bool finite_float(float x) {
  return __builtin_isfinite(x);
}

static bool finite_double(double x) {
  return __builtin_isfinite(x);
}

static float finite_or(float x, float fallback) {
  return finite_float(x) ? x : fallback;
}

static float clamp(float x, float lo, float hi) {
  x = finite_or(x, lo);
  return x < lo ? lo : (x > hi ? hi : x);
}

static float zap(float x) {
  x = finite_or(x, 0.0f);
  return fabsf(x) < 1.0e-20f ? 0.0f : x;
}

static int nearest_int(float x) {
  x = finite_or(x, 0.0f);
  return static_cast<int>(x + (x >= 0.0f ? 0.5f : -0.5f));
}

static float quantize_2(float x) {
  x = finite_or(x, 0.0f);
  const float scaled = x * 100.0f;
  const int32_t rounded = static_cast<int32_t>(scaled + (scaled >= 0.0f ? 0.5f : -0.5f));
  return static_cast<float>(rounded) * 0.01f;
}

static float sample_rate(const Plugin* p) {
  return (p && finite_float(p->sr) && p->sr >= 1000.0f && p->sr <= 384000.0f) ? p->sr : kRefSampleRate;
}

static float time_coef_ms(const Plugin* p, float ms) {
  ms = clamp(ms, 0.1f, 20000.0f);
  const float sr = sample_rate(p);
  return finite_or(expf(-1.0f / (0.001f * ms * sr)), 0.0f);
}

static float wrap_phase01(float x) {
  if (!finite_float(x)) return 0.0f;
  while (x >= 1.0f) x -= 1.0f;
  while (x < 0.0f) x += 1.0f;
  return x;
}

static float semitone_ratio(float semitones) {
  return finite_or(powf(2.0f, semitones / 12.0f), 1.0f);
}

static float midi_to_hz(int note) {
  note = note < 0 ? 0 : (note > 127 ? 127 : note);
  return finite_or(440.0f * powf(2.0f, (static_cast<float>(note) - 69.0f) / 12.0f), 440.0f);
}

static float soft_clip(float x) {
  x = finite_or(x, 0.0f);
  return finite_or(tanhf(x), 0.0f);
}

static int control_switch(float x) {
  return x >= 0.5f ? 1 : 0;
}

static uint32_t next_u32(Voice* p) {
  p->rng = p->rng * 1664525u + 1013904223u;
  return p->rng;
}

static float frand(Voice* p) {
  return ((next_u32(p) >> 8) & 0xFFFFu) / 32768.0f - 1.0f;
}

// Quadratic correction on either side of a discontinuity.
static float blep(float t,float dt) {
  if (t<dt) { float u=1-t/dt; return -u*u; }
  if (t>1-dt) { float u=1+(t-1)/dt; return u*u; }
  return 0;
}

// Octave banks with 1..256 harmonics and at least four points per
// highest partial. Build once outside run. Interpolate phase and bands.
static void build_bank(Plugin* p) {
  for (int i=0;i<1024;i++) {
    double sum=0;
    int h=1;
    for (int band=0;band<9;band++) {
      for (;h<=(1<<band);h++)
        sum-=2.*sin(6.283185307179586*i*h/1024.)/(3.141592653589793*h);
      p->bank[band][i]=(float)sum;
    }
  }
  for (auto& row:p->bank) row[1024]=row[0];
}

static float lookup(const Plugin* p,float phase,float dt) {
  float octave=clamp(log2f(.5f/dt)-1.f,0.f,8.f);
  int k=(int)octave;
  float index=phase>=1.f ? 0.f : phase*1024.f;
  int i=(int)index;
  auto at=[&](int band){
    const float* t=p->bank[band];
    return t[i]+(index-i)*(t[i+1]-t[i]);
  };
  return k==8 ? at(8) : at(k)+(octave-k)*(at(k+1)-at(k));
}
static float osc_wave(const Plugin* p,float phase, int wave, float shape, float pw,float dt) {
  phase = wrap_phase01(phase);
  wave = wave < 0 ? 0 : (wave > 4 ? 4 : wave);
  shape = clamp(shape, 0.0f, 1.0f);
  pw = clamp(pw, 0.05f, 0.95f);

  const float sine = sinf(kTwoPi * phase);
  const bool table=p->tables && control_switch(*p->tables);
  const float saw = (wave==1 || wave==3) ? 0.f : (table ? lookup(p,phase,dt) : phase*2-1-blep(phase,dt));
  const float tri = 1.0f - 4.0f * fabsf(phase - 0.5f);

  switch (wave) {
    case 0: {
      const float body = saw + sinf(kTwoPi * phase * 2.0f) * 0.35f * shape;
      return clamp(body, -1.0f, 1.0f);
    }
    case 1: {
      const float bend = soft_clip(tri * (1.0f + shape * 8.0f));
      return clamp(tri * (1.0f - shape) + bend * shape, -1.0f, 1.0f);
    }
    case 2: {
      const float width = clamp(pw + (shape - 0.5f) * 0.45f, 0.05f, 0.95f);
      const float edge=wrap_phase01(phase-width);
      if (table) return lookup(p,edge,dt)-saw+2*width-1;
      return (phase<width ? 1.f : -1.f)+blep(phase,dt)-blep(edge,dt);
    }
    case 3: {
      return clamp(sine + sinf(kTwoPi * phase * 2.0f) * shape * 0.25f, -1.0f, 1.0f);
    }
    default: {
      const float x = saw * (0.30f + 0.70f * shape) + sine;
      return clamp(soft_clip(x * (1.0f + shape * 10.0f)), -1.0f, 1.0f);
    }
  }
}

static float process_filter(Voice* p, float sr, float x, float cutoff_hz, float resonance, int mode) {
  x = finite_or(x, 0.0f);
  cutoff_hz = clamp(cutoff_hz, kMinCutoff, sr * kNyquistSafety);
  resonance = clamp(resonance, 0.0f, 1.0f);
  mode = mode < 0 ? 0 : (mode > 2 ? 2 : mode);

  const float f = clamp(2.0f * sinf(kPi * cutoff_hz / sr), 0.00001f, 0.95f);
  const float damping = clamp(1.55f - resonance * 1.45f, 0.10f, 1.55f);

  p->svf_lp += f * p->svf_bp;
  float hp = x - p->svf_lp - damping * p->svf_bp;
  p->svf_bp += f * hp;

  p->svf_lp = zap(clamp(p->svf_lp, -8.0f, 8.0f));
  p->svf_bp = zap(clamp(p->svf_bp, -8.0f, 8.0f));
  hp = zap(clamp(hp, -8.0f, 8.0f));

  switch (mode) {
    case 1:
      return finite_or(p->svf_bp, 0.0f);
    case 2:
      return finite_or(hp, 0.0f);
    default:
      return finite_or(p->svf_lp, 0.0f);
  }
}

static void init_plugin(Plugin* p, float sr) {
  memset(p, 0, sizeof(Plugin));
  p->sr = sr;
  build_bank(p);
  for (uint32_t i = 0; i < kParamCount; ++i) {
    p->controls[i] = nullptr;
    p->smooth[i] = kParamDefs[i].def;
  }
}

static void reset_dsp_state(Plugin* p) {
  if (!p) return;
  p->count=0;
  p->serial=0;
  p->blend=p->morph ? clamp(*p->morph,0,1) : 0;
  p->limit=1;
  p->pitch_bend=p->lfo_phase=0;
  memset(p->voices,0,sizeof(p->voices));
  for (unsigned i=0;i<kParamCount;++i) {
    auto d=kParamDefs[i];
    p->smooth[i]=p->controls[i]?clamp(finite_or(*p->controls[i],d.def),d.min,d.max):d.def;
  }
}

static void trigger(Plugin* p,Voice& v,int key,bool legato) {
  const bool fresh=v.stage==ENV_IDLE;
  if (fresh) {
    v=Voice{};
    v.rng=0x48594452u+(uint32_t)(&v-p->voices);
  }
  v.age=++p->serial;
  v.active_note=key;
  v.note_hz_target=clamp(midi_to_hz(key),10.f,p->sr*kNyquistSafety);
  if (fresh || p->smooth[P_GLIDE_MS]<=.001f) v.note_hz_current=v.note_hz_target;
  const float a=p->smooth[P_VELOCITY_AMT];
  v.velocity_gain=1-a+a*p->velocity[key]/127.f;
  if (legato && !fresh && v.stage!=ENV_RELEASE_STAGE) return;
  if (control_switch(p->smooth[P_OSC_SYNC]))
    v.osc1_phase=v.osc2_phase=v.sub_phase=v.last_fm=0;
  v.stage=ENV_ATTACK_STAGE;
}

static void dispatch(Plugin* p,const uint8_t* m) {
  const int status=m[0]&240, key=m[1], value=m[2];
  if (key>127 || value>127) return;
  if (status==224) {p->pitch_bend=((value<<7)+key-8192)/8192.f;return;}
  if (status==176 && (key==120 || key==123)) {
    p->count=0;
    for (auto& v:p->voices) if(v.stage!=ENV_IDLE)
      v.stage=key==120 ? ENV_IDLE : ENV_RELEASE_STAGE;
    return;
  }
  if (status!=128 && status!=144) return;
  const bool on=status==144 && value;
  const bool leg=p->legato && control_switch(*p->legato);
  if (p->limit==1) {
    int i=0;
    while(i<p->count && p->held[i]!=key) ++i;
    const bool top=i==p->count-1;
    if (i<p->count) {
      --p->count;
      memmove(p->held+i,p->held+i+1,p->count-i);
    } else if (!on) return;
    if (on) {
      p->held[p->count++]=key;
      p->velocity[key]=value;
      trigger(p,p->voices[0],key,leg && p->count>1);
    } else if (top) {
      if (p->count) trigger(p,p->voices[0],p->held[p->count-1],leg);
      else p->voices[0].stage=ENV_RELEASE_STAGE;
    }
    return;
  }
  Voice *same=nullptr,*idle=nullptr,*tail=nullptr,*old=nullptr;
  for (int i=0;i<p->limit;i++) {
    Voice* v=p->voices+i;
    if (v->stage==ENV_IDLE) {if(!idle) idle=v;continue;}
    if (v->active_note==key) same=v;
    if (v->stage==ENV_RELEASE_STAGE && (!tail || v->env<tail->env)) tail=v;
    if (!old || v->age<old->age) old=v;
  }
  if (!on) {if (same) same->stage=ENV_RELEASE_STAGE;return;}
  Voice* v=same?same:idle?idle:tail?tail:old;
  if (!same) v->stage=ENV_IDLE;
  p->velocity[key]=value;
  trigger(p,*v,key,false);
}



static float update_env(Voice* p, float atk_step, float dec_step, float sus, float rel_step) {
  sus = clamp(sus, 0.0f, 1.0f);

  switch (p->stage) {
    case ENV_ATTACK_STAGE:
      p->env += (1.0f - p->env) * atk_step;
      if (p->env >= 0.999f) {
        p->env = 1.0f;
        p->stage = ENV_DECAY_STAGE;
      }
      break;
    case ENV_DECAY_STAGE:
      p->env += (sus - p->env) * dec_step;
      if (fabsf(p->env - sus) < 0.0005f) {
        p->env = sus;
        p->stage = ENV_SUSTAIN_STAGE;
      }
      break;
    case ENV_SUSTAIN_STAGE:
      p->env = sus;
      break;
    case ENV_RELEASE_STAGE:
      p->env += (0.0f - p->env) * rel_step;
      if (p->env <= 0.00005f) {
        p->env = 0.0f;
        p->stage = ENV_IDLE;
      }
      break;
    default:
      p->env = 0.0f;
      break;
  }

  p->env = zap(clamp(p->env, 0.0f, 1.0f));
  return p->env;
}

static LV2_Handle instantiate(const LV2_Descriptor*, double rate, const char*, const LV2_Feature* const* features) {
  Plugin* p = static_cast<Plugin*>(malloc(sizeof(Plugin)));
  if (!p) return nullptr;
  const float sr = (finite_double(rate) && rate >= 1000.0 && rate <= 384000.0) ? static_cast<float>(rate) : kRefSampleRate;
  init_plugin(p, sr);
  struct Map {void* handle; uint32_t (*map)(void*,const char*);};
  for(auto f=features;f && *f; ++f)
    if ((*f)->data && !strcmp((*f)->URI,"http://lv2plug.in/ns/ext/urid#map")) {
      auto map=static_cast<const Map*>((*f)->data);
      if(map->map) p->midi_type=map->map(map->handle,LV2_MIDI__MidiEvent);
    }
  return p;
}

static void connect_port(LV2_Handle instance, uint32_t port, void* data) {
  Plugin* p = static_cast<Plugin*>(instance);
  if (!p) return;

  switch (port) {
    case 32: p->legato=static_cast<const float*>(data);break;
    case 33: p->poly=static_cast<const float*>(data);break;
    case 34: p->tables=static_cast<const float*>(data);break;
    case 35: p->morph=static_cast<const float*>(data);break;
    case MIDI_IN:
      p->midi_in = static_cast<const LV2_Atom_Sequence*>(data);
      break;
    case OUT_L:
      p->out_l = static_cast<float*>(data);
      break;
    case OUT_R:
      p->out_r = static_cast<float*>(data);
      break;
    case OSC1_WAVE:
      p->controls[P_OSC1_WAVE] = static_cast<const float*>(data);
      break;
    case OSC1_SHAPE:
      p->controls[P_OSC1_SHAPE] = static_cast<const float*>(data);
      break;
    case OSC1_PW:
      p->controls[P_OSC1_PW] = static_cast<const float*>(data);
      break;
    case OSC1_OCT:
      p->controls[P_OSC1_OCT] = static_cast<const float*>(data);
      break;
    case OSC1_SEMI:
      p->controls[P_OSC1_SEMI] = static_cast<const float*>(data);
      break;
    case OSC1_DETUNE:
      p->controls[P_OSC1_DETUNE] = static_cast<const float*>(data);
      break;
    case OSC2_WAVE:
      p->controls[P_OSC2_WAVE] = static_cast<const float*>(data);
      break;
    case OSC2_LEVEL:
      p->controls[P_OSC2_LEVEL] = static_cast<const float*>(data);
      break;
    case OSC2_OCT:
      p->controls[P_OSC2_OCT] = static_cast<const float*>(data);
      break;
    case OSC2_SEMI:
      p->controls[P_OSC2_SEMI] = static_cast<const float*>(data);
      break;
    case OSC2_DETUNE:
      p->controls[P_OSC2_DETUNE] = static_cast<const float*>(data);
      break;
    case OSC_SYNC:
      p->controls[P_OSC_SYNC] = static_cast<const float*>(data);
      break;
    case FM_AMOUNT:
      p->controls[P_FM_AMOUNT] = static_cast<const float*>(data);
      break;
    case SUB_LEVEL:
      p->controls[P_SUB_LEVEL] = static_cast<const float*>(data);
      break;
    case NOISE_LEVEL:
      p->controls[P_NOISE_LEVEL] = static_cast<const float*>(data);
      break;
    case MIX_BALANCE:
      p->controls[P_MIX_BALANCE] = static_cast<const float*>(data);
      break;
    case FILTER_MODE:
      p->controls[P_FILTER_MODE] = static_cast<const float*>(data);
      break;
    case FILTER_CUTOFF:
      p->controls[P_FILTER_CUTOFF] = static_cast<const float*>(data);
      break;
    case FILTER_RESONANCE:
      p->controls[P_FILTER_RESONANCE] = static_cast<const float*>(data);
      break;
    case FILTER_ENV_AMT:
      p->controls[P_FILTER_ENV_AMT] = static_cast<const float*>(data);
      break;
    case ENV_ATTACK:
      p->controls[P_ENV_ATTACK] = static_cast<const float*>(data);
      break;
    case ENV_DECAY:
      p->controls[P_ENV_DECAY] = static_cast<const float*>(data);
      break;
    case ENV_SUSTAIN:
      p->controls[P_ENV_SUSTAIN] = static_cast<const float*>(data);
      break;
    case ENV_RELEASE:
      p->controls[P_ENV_RELEASE] = static_cast<const float*>(data);
      break;
    case LFO_RATE:
      p->controls[P_LFO_RATE] = static_cast<const float*>(data);
      break;
    case LFO_DEPTH:
      p->controls[P_LFO_DEPTH] = static_cast<const float*>(data);
      break;
    case VELOCITY_AMT:
      p->controls[P_VELOCITY_AMT] = static_cast<const float*>(data);
      break;
    case DRIVE:
      p->controls[P_DRIVE] = static_cast<const float*>(data);
      break;
    case GLIDE_MS:
      p->controls[P_GLIDE_MS] = static_cast<const float*>(data);
      break;
  }
}

static void activate(LV2_Handle instance) {
  reset_dsp_state(static_cast<Plugin*>(instance));
}

static void run(LV2_Handle instance, uint32_t nframes) {
  Plugin* p = static_cast<Plugin*>(instance);
  if (!p || !p->out_l || !p->out_r) return;

  if (!nframes) return;
  const int limit=p->poly ? nearest_int(clamp(*p->poly,1,128)):1;
  if (p->limit!=limit) {
    p->count=0;
    if (limit==1 || p->limit==1) memset(p->voices,0,sizeof(p->voices));
    else for(int j=limit;j<p->limit;++j) p->voices[j].stage=ENV_IDLE;
    p->limit=limit;
  }
  const auto* seq=p->midi_in;
  size_t bytes=seq && seq->atom.size>=8 ? seq->atom.size-8 : 0;
  auto next=bytes ? reinterpret_cast<const uint8_t*>(seq)+sizeof(LV2_Atom)+8 : nullptr;
  const float gain=1.f/sqrtf((float)limit);

  const float sr = sample_rate(p);
  const float smooth_step = 1.0f - time_coef_ms(p, 8.0f);

  // LV2 controls are scalar per block. Keep smoothing sample-accurate until
  // the original recurrence reaches a fixed point. No epsilon or snapping.
  float attack=0, decay=0, release=0, glide_step=0;
  float ratio1=1, ratio2=1;
  unsigned moving[kParamCount], active=0;
  float block_target[kParamCount];
  for (unsigned j=0; j<kParamCount; ++j) {
    const auto& d=kParamDefs[j];
    const float raw = clamp(p->controls[j]?*p->controls[j]:d.def, d.min, d.max);
    block_target[j]=kDiscreteParam[j]?float(nearest_int(raw)):quantize_2(raw);
  }
  auto advance_control = [&](unsigned i) {
    const ParamDef* def = &kParamDefs[i];
    const float target=block_target[i];

    if (kDiscreteParam[i]) {
      p->smooth[i] = clamp(target, def->min, def->max);
    } else {

      p->smooth[i] += (target - p->smooth[i]) * smooth_step;
      p->smooth[i] = zap(clamp(p->smooth[i], def->min, def->max));
    }
  };
  for (uint32_t i = 0; i < nframes; ++i) {
    if (!i) {
      for (unsigned j=0; j<kParamCount; ++j) {
        const float before=p->smooth[j];
        advance_control(j);
        if (p->smooth[j]!=before) moving[active++]=j;
      }
    } else {
      for (unsigned j=0; j<active; ++j) advance_control(moving[j]);
    }
    const float morph=p->morph ? clamp(*p->morph,0,1) : 0;
    p->blend+=(morph-p->blend)*smooth_step;
    if (fabsf(morph-p->blend)<1e-6f) p->blend=morph;
    while(bytes>=sizeof(LV2_Atom_Event)) {
      const auto* ev=reinterpret_cast<const LV2_Atom_Event*>(next);
      if (ev->time.frames>i) break;
      const size_t padded=(size_t(ev->body.size)+7)&~size_t(7);
      if (padded>bytes-sizeof(*ev)) {bytes=0;break;}
      if (ev->body.size>=3 && (!p->midi_type || ev->body.type==p->midi_type))
        dispatch(p,next+sizeof(*ev));
      next+=sizeof(*ev)+padded;
      bytes-=sizeof(*ev)+padded;
    }
    p->lfo_phase=wrap_phase01(p->lfo_phase+p->smooth[P_LFO_RATE]/sr);
    const float lfo=sinf(kTwoPi*p->lfo_phase);
    // All voices share the envelope controls and tuning offsets.
    if (!i || active) {
      attack=1.f-time_coef_ms(p,p->smooth[P_ENV_ATTACK]);
      decay=1.f-time_coef_ms(p,p->smooth[P_ENV_DECAY]);
      release=1.f-time_coef_ms(p,p->smooth[P_ENV_RELEASE]);
      glide_step=1.f-time_coef_ms(p,p->smooth[P_GLIDE_MS]);
      const float osc1_pitch = static_cast<float>(nearest_int(p->smooth[P_OSC1_OCT])) * 12.0f + static_cast<float>(nearest_int(p->smooth[P_OSC1_SEMI])) + p->smooth[P_OSC1_DETUNE] * 0.01f;
      const float osc2_pitch = static_cast<float>(nearest_int(p->smooth[P_OSC2_OCT])) * 12.0f + static_cast<float>(nearest_int(p->smooth[P_OSC2_SEMI])) + p->smooth[P_OSC2_DETUNE] * 0.01f;
      ratio1=semitone_ratio(osc1_pitch);
      ratio2=semitone_ratio(osc2_pitch);
    }
    const float bend_ratio=semitone_ratio(p->pitch_bend * 2.0f);
    float mix=0;
    for(int slot=0;slot<limit;++slot) {
    Voice* v=p->voices+slot;
    if (v->stage==ENV_IDLE) continue;

      const float env = update_env(v, attack, decay, p->smooth[P_ENV_SUSTAIN], release);

      const float glide_ms = p->smooth[P_GLIDE_MS];
      if (glide_ms > 0.001f) {

        v->note_hz_current += (v->note_hz_target - v->note_hz_current) * glide_step;
      } else {
        v->note_hz_current = v->note_hz_target;
      }

      const float base_hz = clamp(v->note_hz_current * bend_ratio, 10.0f, sr * kNyquistSafety);


      float osc1_hz = clamp(base_hz * ratio1, 10.0f, sr * kNyquistSafety);
      float osc2_hz = clamp(base_hz * ratio2, 10.0f, sr * kNyquistSafety);
      float sub_hz = clamp(base_hz * 0.5f, 10.0f, sr * kNyquistSafety);

      const float lfo_depth = clamp(p->smooth[P_LFO_DEPTH], 0.0f, 1.0f);
      const float pw_mod = clamp(p->smooth[P_OSC1_PW] + lfo * lfo_depth * 0.20f, 0.05f, 0.95f);

      const float osc1_prev = v->osc1_phase;
      v->osc1_phase = wrap_phase01(v->osc1_phase + osc1_hz / sr);
      const bool osc1_wrapped = v->osc1_phase < osc1_prev;
      const float step1=osc1_hz/sr,step2=osc2_hz/sr;
      const bool reset=osc1_wrapped && control_switch(p->smooth[P_OSC_SYNC]);
      const float free_phase=wrap_phase01(v->osc2_phase+step2);
      const float after=clamp(v->osc1_phase/step1,0,1);
      v->osc2_phase=reset ? after*step2 : free_phase;
      v->sub_phase=wrap_phase01(v->sub_phase+sub_hz/sr);
      const int wave2=nearest_int(p->smooth[P_OSC2_WAVE]);
      const float shape=p->smooth[P_OSC1_SHAPE];
      auto slave=[&](float t){return osc_wave(p,t,wave2,shape,pw_mod,step2);};
      float osc2=slave(v->osc2_phase);
      if (reset) {
        // Fractional reset: blend the continuation and the restarted waveform.
        const float residual=1-after;
        osc2+=(slave(free_phase)-osc2)*.5f*residual*residual;
      }
      const float fm=osc2*p->smooth[P_FM_AMOUNT]*p->smooth[P_FM_AMOUNT]*.18f;
      const int wave1=nearest_int(p->smooth[P_OSC1_WAVE]);
      const float dt=clamp(fabsf(step1+fm-v->last_fm),step1,.49f);
      v->last_fm=fm;
      float osc1=osc_wave(p,v->osc1_phase+fm,wave1,shape,pw_mod,dt);
      if (p->blend>0 && wave1!=wave2) {
        const float dest=osc_wave(p,v->osc1_phase+fm,wave2,shape,pw_mod,dt);
        osc1+=p->blend*(dest-osc1);
      }
      const float sub = sinf(kTwoPi * v->sub_phase);
      const float noise = frand(v) * 0.45f;

      const float bal = clamp(p->smooth[P_MIX_BALANCE], -1.0f, 1.0f);
      const float w1 = 0.5f * (1.0f - bal);
      const float w2 = 0.5f * (1.0f + bal);
      float signal = osc1 * w1 + osc2 * w2 * p->smooth[P_OSC2_LEVEL] + sub * p->smooth[P_SUB_LEVEL] + noise * p->smooth[P_NOISE_LEVEL];

      signal *= env * v->velocity_gain;

      const float env_cut = p->smooth[P_FILTER_ENV_AMT] * env;
      const float lfo_cut = lfo * lfo_depth * 12.0f;
      const float cutoff = clamp(p->smooth[P_FILTER_CUTOFF] * semitone_ratio(env_cut + lfo_cut), kMinCutoff, sr * kNyquistSafety);
      const int fmode = nearest_int(p->smooth[P_FILTER_MODE]);
      signal = process_filter(v, sr, signal, cutoff, p->smooth[P_FILTER_RESONANCE], fmode);

      const float drive = clamp(p->smooth[P_DRIVE], 0.0f, 1.0f);
      if (drive > 0.0001f) {
        signal = soft_clip(signal * (1.0f + drive * 10.0f)) / (1.0f + drive * 0.8f);
      }
      mix+=finite_or(signal,0.f);
    }
    p->out_l[i]=p->out_r[i]=clamp(mix*gain,-1.f,1.f);
  }
}

static void cleanup(LV2_Handle instance) {
  free(instance);
}

static const LV2_Descriptor descriptor = {kUri, instantiate, connect_port, activate, run, nullptr, cleanup, nullptr};

extern "C" LV2_SYMBOL_EXPORT const LV2_Descriptor* lv2_descriptor(uint32_t index) {
  return index == 0 ? &descriptor : nullptr;
}
