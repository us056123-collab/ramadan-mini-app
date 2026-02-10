<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Ramadan – A Month That Changes Hearts</title>

<link href="https://fonts.googleapis.com/css2?family=Poppins:wght@300;500;700&family=Amiri&display=swap" rel="stylesheet">

<style>
:root{
  --bg:#0f2a24;
  --card:#143b33;
  --gold:#d4af37;
  --text:#f5f5f5;
}
body{
  margin:0;
  font-family:Poppins,sans-serif;
  background:var(--bg);
  color:var(--text);
}
header{text-align:center;padding:20px;}
header h1{color:var(--gold);}
nav{
  display:flex;
  gap:8px;
  justify-content:center;
  flex-wrap:wrap;
}
nav button{
  background:var(--card);
  color:white;
  border:none;
  padding:8px 14px;
  border-radius:20px;
}
section{display:none;padding:20px;}
section.active{display:block;}
.card{
  background:var(--card);
  padding:15px;
  border-radius:15px;
  margin-bottom:15px;
  animation:fade .6s ease;
}
.arabic{font-family:Amiri;font-size:22px;text-align:right;}
.share{background:var(--gold);border:none;padding:6px 10px;border-radius:10px;}
@keyframes fade{
  from{opacity:0;transform:translateY(20px);}
  to{opacity:1;transform:none;}
}
</style>
</head>

<body>

<header>
  <h1>Ramadan 🌙</h1>
  <p>A Month That Changes Hearts</p>
</header>

<nav>
  <button onclick="show('home')">Home</button>
  <button onclick="show('prayer')">Prayer</button>
  <button onclick="show('hadith')">Ahadees</button>
  <button onclick="show('tasbeeh')">Tasbeeh</button>
  <button onclick="show('calendar')">Calendar</button>
</nav>

<!-- HOME -->
<section id="home" class="active">
  <div class="card">
    <h3>Daily Reminder</h3>
    <p id="daily"></p>
  </div>
</section>

<!-- PRAYER -->
<section id="prayer">
  <div class="card">
    <h3>Prayer Times</h3>
    <p id="loc">Detecting location...</p>
    <ul id="times"></ul>
  </div>
</section>

<!-- HADITH -->
<section id="hadith">
  <div class="card">
    <h3>Virtue of Ramadan</h3>
    <div class="arabic">
      إِذَا جَاءَ رَمَضَانُ فُتِّحَتْ أَبْوَابُ الْجَنَّةِ
    </div>
    <p>جب رمضان آتا ہے جنت کے دروازے کھول دیے جاتے ہیں</p>
    <p>Ramadan sirf mahina nahi, Allah ki direct invitation hai.</p>
    <small>— Sahih Bukhari</small><br><br>
    <button class="share" onclick="share()">Share</button>
  </div>
</section>

<!-- TASBEEH -->
<section id="tasbeeh">
  <div class="card">
    <h3>Tasbeeh</h3>
    <h1 id="count">0</h1>
    <button onclick="inc()">+</button>
    <button onclick="reset()">Reset</button>
  </div>
</section>

<!-- CALENDAR -->
<section id="calendar">
  <div class="card">
    <h3>Ramadan Calendar</h3>
    <div id="days"></div>
  </div>
</section>

<script>
function show(id){
  document.querySelectorAll('section').forEach(s=>s.classList.remove('active'));
  document.getElementById(id).classList.add('active');
}

// Daily reminder
const reminders=[
  "Ramadan sirf bhooka rehna nahi, dil saaf karna hai",
  "Allah ek sajde ki doori par hai",
  "Aaj ka rozah tumhari rooh ko strong bana raha hai"
];
document.getElementById("daily").innerText =
reminders[new Date().getDate()%reminders.length];

// Tasbeeh
let c=0;
function inc(){count.innerText=++c;}
function reset(){c=0;count.innerText=0;}

// Prayer times
navigator.geolocation.getCurrentPosition(p=>{
  fetch(`https://api.aladhan.com/v1/timings?latitude=${p.coords.latitude}&longitude=${p.coords.longitude}&method=2`)
  .then(r=>r.json())
  .then(d=>{
    let t=d.data.timings;
    loc.innerText="Prayer times loaded";
    times.innerHTML=`
      <li>Fajr: ${t.Fajr}</li>
      <li>Dhuhr: ${t.Dhuhr}</li>
      <li>Asr: ${t.Asr}</li>
      <li>Maghrib (Iftar): ${t.Maghrib}</li>
      <li>Isha: ${t.Isha}</li>
    `;
  });
});

// Calendar
let deeds=[
  "Aaj kisi ko maaf karo",
  "Aaj kisi ki madad karo",
  "Aaj Quran ka aik page parho",
  "Aaj gussa control karo"
];
let html="";
for(let i=1;i<=30;i++){
  html+=`<p>🌙 Day ${i} – ${deeds[i%deeds.length]}</p>`;
}
days.innerHTML=html;

// Share
function share(){
  navigator.share?.({text:"Ramadan reminder 🌙 Allah qareeb hai"});
}
</script>

</body>
</html>
