# cartoon-shorts-film — «بنطلونات انفجرت»

فيلم Short رأسي (1080×1920، 30 fps، 60.56 ثانية) بصوت عربي، مبني بمحرك
**Cartoon Shorts** (C++ / OpenGL) وskill `cartoon-shorts`.

## الفيلم النهائي

- `short_pants.mp4` — النسخة الكاملة 1080×1920، 30 fps، 60.56 ث، صوت عربي + كابشن محروق (32.9 MB).
- Releases: https://github.com/proa28518-creator/cartoon-shorts-film/releases

## المحتويات

| المسار | الوصف |
|---|---|
| `cartoon-shorts/` | مهارة Cartoon Shorts كاملة: `SKILL.md`، `engine/`، `scripts/short.py`، القوالب والمراجع. |
| `films/short_pants/short_pants.cpp` | مشهد الفيلم: 28 لقطة تتبع صوت «بنطلونات انفجرت». |
| `films/short_pants/short_pants_timing.txt` | أطوال اللقطات (المجموع 60.56 ث). |
| `films/short_pants/voice.wav` | الصوت الأصلي (60.56 ث، مونو 24 kHz). |
| `films/short_pants/captions.ass` | كابشن عربي متزامن مع الكلمات (158 سطرًا). |
| `assets/fonts/Cairo.ttf` | خط عربي للكابشن. |
| `.github/workflows/ci.yml` | بناء المشهد + صور اختبار عند كل push. |
| `.github/workflows/render.yml` | **ريندر على GitHub عبر 20 job متوازية** ثم دمج + صوت + كابشن + Release. |

## الريندر على GitHub (20 جهاز بالتوازي)

من صفحة Actions → **Render Short (20 parallel chunks)** → Run workflow،
أو من الطرفية:

```bash
gh workflow run render.yml -R proa28518-creator/cartoon-shorts-film
# اختبار سريع بحجم نصفي:
gh workflow run render.yml -R proa28518-creator/cartoon-shorts-film -f half=true
```

الـ workflow:

1. **preflight** — يحسب مدة الفيلم من ملف التوقيت.
2. **render_chunk × 20** — كل job يثبّت clang/EGL/FFmpeg، يبني المشهد،
   ثم يرندر شريحة زمنية (`--from`/`--to`) بحجم 1080×1920، ويرفعها كـ artifact.
3. **merge** — يدمج الشرائح، يحرق الكابشن العربي (ASS + خط Cairo)،
   يضيف الصوت، يرفع `short_pants.mp4` كـ artifact وينشئ GitHub Release.

## الريندر محليًا

```bash
# الأدوات (Termux/Android): clang و FFmpeg و libglvnd-dev، ثم:
export EGL_PLATFORM=surfaceless   # Mesa llvmpipe (OpenGL 4.6)
cd cartoon-shorts
python3 scripts/short.py check
python3 scripts/short.py stills ../films/short_pants/short_pants.cpp 0.62,18,49.2 --width 400
# لقطة واحدة نصف الحجم:
python3 scripts/short.py shot ../films/short_pants/short_pants.cpp boom --half
# الفيلم كامل محليًا (بطيء على llvmpipe — الأفضل على GitHub):
python3 scripts/short.py film ../films/short_pants/short_pants.cpp --voice ../films/short_pants/voice.wav
```

> ملاحظة: محرك `cartoon-shorts` يرسم كابشن إنجليزي بخط لاتيني فقط؛ لذلك
> الكابشن العربي يُحرق في مرحلة الدمج بـ ffmpeg/libass من `captions.ass`.

## المشهد (28 لقطة)

`pants_bang` → `throw_out` → `not_alone` → `others` → `on_fire` → `clothesline`
→ `what_makes` → `sun_eye` → `flower` → `poison` → `meadows` → `crazy` → `milk`
→ `government` → `spray` → `spray_wide` → `spray_pants` → `evaporate`
→ `hidden` → `oxygen` → `sulfur` → `heater` → `boom` → `run` → `learn`
→ `gone` → `flower_wide` → `flower_end`
