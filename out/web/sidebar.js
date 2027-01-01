// The desktop shell keeps the sidebar preference even when the window
// temporarily narrows to the phone layout.
export function setupSidebar() {
  const layout = document.querySelector(".window");
  const sidebar = layout.querySelector(".sidebar");
  const desktop = matchMedia("(min-width: 761px)");
  const key = "earshot.sidebarHidden";
  const button = document.createElement("button");
  button.type = "button";
  button.className = "icon-button sidebar-toggle desktop-only";
  button.title = "Toggle Sidebar (Ctrl+Alt+S)";
  button.setAttribute("aria-label", "Toggle sidebar");
  button.setAttribute("aria-keyshortcuts", "Control+Alt+S");
  sidebar.id ||= "earshot-sidebar";
  button.setAttribute("aria-controls", sidebar.id);
  layout.querySelector(".brand").before(button);

  function setHidden(hidden) {
    layout.classList.toggle("sidebar-hidden", hidden);
    button.setAttribute("aria-expanded", String(!hidden));
    sidebar.inert = hidden;
  }

  function toggle() {
    const hidden = !layout.classList.contains("sidebar-hidden");
    setHidden(hidden);
    try { localStorage.setItem(key, String(hidden)); } catch {}
  }

  let hidden = false;
  try { hidden = localStorage.getItem(key) === "true"; } catch {}
  setHidden(hidden);
  button.addEventListener("click", toggle);
  window.addEventListener("keydown", event => {
    if (desktop.matches && !event.repeat && !event.defaultPrevented &&
        event.ctrlKey && event.altKey && !event.metaKey && !event.shiftKey &&
        (event.code === "KeyS" || event.key.toLowerCase() === "s")) {
      event.preventDefault();
      event.stopPropagation();
      toggle();
      button.focus();
    }
  }, { capture: true });
}
