# הוראות העלאה ל-GitHub

## דרך 1: GitHub Desktop (מומלץ)

1. הורד והתקן GitHub Desktop: https://desktop.github.com/
2. פתח את GitHub Desktop
3. לחץ על "Clone a repository from the Internet"
4. הזן את הכתובת: `https://github.com/yarinh5/Distributed-Monitoring-System`
5. בחר תיקייה מקומית (לא את התיקייה הנוכחית)
6. לחץ "Clone"
7. העתק את כל הקבצים מהתיקייה הנוכחית לתיקייה החדשה
8. ב-GitHub Desktop, לחץ "Commit to main"
9. לחץ "Push origin"

## דרך 2: העלאה ידנית דרך הדפדפן

1. לך ל: https://github.com/yarinh5/Distributed-Monitoring-System
2. לחץ על "uploading an existing file"
3. גרור את הקבצים הבאים:
   - `README.md`
   - `simple_agent.cpp`
   - `simple_collector.cpp`
   - `build_simple.bat`
   - `build_collector.bat`
   - `.gitignore`
   - `LICENSE`
   - `test_system.py`
   - כל התיקיות: `src/`, `tests/`, `docs/`, `examples/`
4. כתוב הודעה: "Initial commit - Distributed Monitoring System"
5. לחץ "Commit changes"

## דרך 3: Git Command Line

אם יש לך Git מותקן:

```bash
git init
git add .
git commit -m "Initial commit - Distributed Monitoring System"
git branch -M main
git remote add origin https://github.com/yarinh5/Distributed-Monitoring-System.git
git push -u origin main
```

## קבצים להעלאה

הקבצים החשובים להעלאה:
- ✅ `README.md` - תיעוד מלא
- ✅ `simple_agent.cpp` - Agent פשוט
- ✅ `simple_collector.cpp` - Collector פשוט
- ✅ `build_simple.bat` - סקריפט בנייה
- ✅ `build_collector.bat` - סקריפט בנייה נפרד
- ✅ `test_system.py` - בדיקות Python
- ✅ `.gitignore` - קבצים להתעלמות
- ✅ `LICENSE` - רישיון MIT
- ✅ `src/` - קוד מקור מלא
- ✅ `tests/` - בדיקות יחידה
- ✅ `docs/` - תיעוד
- ✅ `examples/` - דוגמאות
