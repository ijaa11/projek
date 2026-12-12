
(function () {
  "use strict";

  var STORAGE_KEY = "taskku-tasks-v1";

  /*  Data awal muncul saat pertama kali dibuka) */
  var seedTasks = [
    { id: 1, name: "Pemrogaman Dasar", desc: "Membuat program python", category: "programing", deadline: "2026-10-20", progress: 75, priority: "High", created: "2026-10-08", done: false, completedAt: "" },
    { id: 2, name: "Aljabar Linear", desc: "Vector dan Matriks", category: "matematika", deadline: "2026-10-25", progress: 50, priority: "High", created: "2026-10-08", done: false, completedAt: "" },
    { id: 3, name: "Arsitektur Komputer", desc: "Presentasi pipeline kelompok 9", category: "kuliah", deadline: "2026-10-18", progress: 30, priority: "Medium", created: "2026-10-10", done: false, completedAt: "" },
    { id: 4, name: "Web Portofolio", desc: "Profil, pengalaman, kemampuan, project", category: "web", deadline: "2026-10-30", progress: 20, priority: "Medium", created: "2026-10-06", done: false, completedAt: "" },
    { id: 5, name: "Tugas Flowchart C++", desc: "Tabel perkalian 8x8 dengan for bersarang", category: "programing", deadline: "2026-10-08", progress: 100, priority: "High", created: "2026-10-06", done: true, completedAt: "2026-10-07" },
    { id: 6, name: "Tugas Studi Islam", desc: "Terminologi dan dinamika studi Islam", category: "kuliah", deadline: "2026-10-05", progress: 100, priority: "Medium", created: "2026-10-02", done: true, completedAt: "2026-10-04" }
  ];

  /* Penyimpanan */
  function loadTasks() {
    try {
      var raw = localStorage.getItem(STORAGE_KEY);
      if (raw) return JSON.parse(raw);
    } catch (e) { /* abaikan, pakai data awal */ }
    return seedTasks.slice();
  }

  function saveTasks() {
    try {
      localStorage.setItem(STORAGE_KEY, JSON.stringify(tasks));
    } catch (e) { /* kalau penyimpanan diblokir, data tetap jalan sampai refresh */ }
  }

  var tasks = loadTasks();
  var editingId = null;
  var query = "";

  /* Elemen  */
  var $ = function (id) { return document.getElementById(id); };

  var dashGrid = $("dash-grid");
  var myGrid = $("my-grid");
  var doneGrid = $("done-grid");
  var form = $("task-form");
  var fName = $("task-name");
  var fDesc = $("task-desc");
  var fCat = $("task-category");
  var fDeadline = $("task-deadline");
  var fProgress = $("task-progress");
  var fPriority = $("task-priority");
  var progressVal = $("progress-val");

  /* Fungsi bantu */
  function pad(n) { return n < 10 ? "0" + n : "" + n; }

  function todayISO() {
    var d = new Date();
    return d.getFullYear() + "-" + pad(d.getMonth() + 1) + "-" + pad(d.getDate());
  }

  function formatDate(iso) {
    if (!iso) return "-";
    var p = iso.split("-");
    var d = new Date(+p[0], +p[1] - 1, +p[2]);
    return d.toLocaleDateString("en-US", { month: "short", day: "numeric", year: "numeric" });
  }

  function esc(text) {
    return String(text == null ? "" : text)
      .replace(/&/g, "&amp;")
      .replace(/</g, "&lt;")
      .replace(/>/g, "&gt;")
      .replace(/"/g, "&quot;");
  }

  function matchesQuery(t) {
    if (!query) return true;
    var text = (t.name + " " + t.desc + " " + t.category + " " + t.priority).toLowerCase();
    return text.indexOf(query) !== -1;
  }

  /* kartu tugas  */
  function cardHTML(t) {
    var today = todayISO();
    var groupClass = t.deadline && t.deadline <= today ? "is-today" : "is-upcoming";
    var late = !t.done && t.deadline && t.deadline < today;
    var dateLabel = t.done ? "Completed: " + formatDate(t.completedAt) : "Created: " + formatDate(t.created);

    return (
      '<article class="card ' + groupClass + (t.done ? " is-done" : "") + '" data-id="' + t.id + '">' +
        '<div class="card-top">' +
          '<input type="checkbox" class="check" data-action="toggle" ' + (t.done ? "checked " : "") + 'aria-label="Tandai selesai">' +
          "<div><h3>" + esc(t.name) + "</h3><small>" + dateLabel + "</small></div>" +
          '<div class="card-actions">' +
            (t.done ? "" : '<button type="button" class="icon-btn" data-action="edit" title="Edit" aria-label="Edit tugas">&#9998;</button>') +
            '<button type="button" class="icon-btn" data-action="delete" title="Hapus" aria-label="Hapus tugas">&#128465;</button>' +
          "</div>" +
        "</div>" +
        '<p class="desc">' + esc(t.desc || "-") + "</p>" +
        '<p class="deadline' + (t.done ? " done" : "") + (late ? " late" : "") + '">Deadline: ' + formatDate(t.deadline) + (late ? " (lewat)" : "") + "</p>" +
        '<div class="bar" style="--p:' + t.progress + '%"><i></i><b>' + t.progress + "%</b></div>" +
        '<div class="tags">' +
          '<span class="chip chip-blue">Category: ' + esc(t.category || "-") + "</span>" +
          '<span class="chip priority-' + esc(t.priority).toLowerCase() + '">Priority: ' + esc(t.priority) + "</span>" +
        "</div>" +
      "</article>"
    );
  }

  function fillGrid(grid, list, emptyText) {
    if (list.length === 0) {
      grid.innerHTML = '<div class="empty">' + emptyText + "</div>";
      return;
    }
    grid.innerHTML = list.map(cardHTML).join("");
  }

  /* Tampilkan semua halaman */
  function render() {
    var active = tasks.filter(function (t) { return !t.done && matchesQuery(t); });
    var finished = tasks.filter(function (t) { return t.done && matchesQuery(t); });

    var emptyActive = query
      ? "Tidak ada tugas yang cocok dengan pencarian."
      : 'Belum ada tugas. <a href="#add-task">Tambah tugas pertamamu</a>.';
    var emptyDone = query
      ? "Tidak ada tugas selesai yang cocok dengan pencarian."
      : "Belum ada tugas yang selesai. Centang lingkaran di kartu untuk menyelesaikannya.";

    fillGrid(dashGrid, active, emptyActive);
    fillGrid(myGrid, active, emptyActive);
    fillGrid(doneGrid, finished, emptyDone);

    $("stat-done").textContent = tasks.filter(function (t) { return t.done; }).length;
    $("stat-active").textContent = tasks.filter(function (t) { return !t.done; }).length;
  }

  /*Preview kartu di halaman Add Task */
  function updatePreview() {
    var p = +fProgress.value;
    progressVal.textContent = p;
    $("pv-name").textContent = fName.value || "Nama tugas";
    $("pv-desc").textContent = fDesc.value || "Deskripsi tugas";
    $("pv-deadline").textContent = "Deadline: " + (fDeadline.value ? formatDate(fDeadline.value) : "-");
    $("pv-bar").style.setProperty("--p", p + "%");
    $("pv-bar-text").textContent = p + "%";
    $("pv-cat").textContent = "Category: " + (fCat.value || "-");
    $("pv-pri").textContent = "Priority: " + fPriority.value;
  }

  function setFormMode(isEdit) {
    $("form-title").textContent = isEdit ? "Edit Task" : "+Add Task";
    $("form-heading").textContent = isEdit ? "Edit Task" : "New Task";
    $("btn-save").textContent = isEdit ? "Update Task" : "Save Changes";
  }

  function resetForm() {
    editingId = null;
    form.reset();
    setFormMode(false);
    setTimeout(updatePreview, 0); // tunggu form.reset selesai
  }

  /*Event: kirim form */
  form.addEventListener("submit", function (e) {
    e.preventDefault();

    var name = fName.value.trim();
    if (!name) { fName.focus(); return; }

    var progress = +fProgress.value;
    var data = {
      name: name,
      desc: fDesc.value.trim(),
      category: fCat.value.trim() || "umum",
      deadline: fDeadline.value,
      progress: progress,
      priority: fPriority.value
    };

    var goesToCompleted = progress === 100;

    if (editingId !== null) {
      tasks.forEach(function (t) {
        if (t.id === editingId) {
          Object.assign(t, data);
          if (progress === 100) { t.done = true; t.completedAt = todayISO(); }
        }
      });
    } else {
      tasks.unshift(Object.assign({
        id: Date.now(),
        created: todayISO(),
        done: goesToCompleted,
        completedAt: goesToCompleted ? todayISO() : ""
      }, data));
    }

    saveTasks();
    resetForm();
    render();
    location.hash = goesToCompleted ? "#completed" : "#my-tasks";
  });

  form.addEventListener("reset", function () {
    editingId = null;
    setFormMode(false);
    setTimeout(updatePreview, 0);
  });

  form.addEventListener("input", updatePreview);
  form.addEventListener("change", updatePreview);

  /* Event: klik di kartu (centang, edit, hapus) */
  function findCardId(el) {
    var card = el.closest(".card");
    return card ? +card.getAttribute("data-id") : null;
  }

  document.addEventListener("change", function (e) {
    if (!e.target.matches('[data-action="toggle"]')) return;
    var id = findCardId(e.target);
    tasks.forEach(function (t) {
      if (t.id === id) {
        t.done = e.target.checked;
        if (t.done) { t.progress = 100; t.completedAt = todayISO(); }
        else { t.completedAt = ""; t.progress = 90; }
      }
    });
    saveTasks();
    render();
  });

  document.addEventListener("click", function (e) {
    var btn = e.target.closest("[data-action]");
    if (!btn || btn.getAttribute("data-action") === "toggle") return;

    var id = findCardId(btn);
    var action = btn.getAttribute("data-action");

    if (action === "delete") {
      var t = tasks.filter(function (x) { return x.id === id; })[0];
      if (t && window.confirm('Hapus tugas "' + t.name + '"?')) {
        tasks = tasks.filter(function (x) { return x.id !== id; });
        saveTasks();
        render();
      }
    }

    if (action === "edit") {
      var task = tasks.filter(function (x) { return x.id === id; })[0];
      if (!task) return;
      editingId = id;
      fName.value = task.name;
      fDesc.value = task.desc;
      fCat.value = task.category;
      fDeadline.value = task.deadline;
      fProgress.value = task.progress;
      fPriority.value = task.priority;
      setFormMode(true);
      updatePreview();
      location.hash = "add-task";
    }
  });

  /*Event: pencarian*/
  $("search").addEventListener("input", function (e) {
    query = e.target.value.trim().toLowerCase();
    render();
  });

  /*Mulai*/
  render();
updatePreview();

setTimeout(function () {
  document.body.classList.add("ready");
}, 2800);
})();
