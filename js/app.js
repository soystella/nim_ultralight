const events = {
  printInBackend: () => app.printInBackend("hello front end from backend")
};

app.on("backendMessage", (message) => {
  document.querySelector("#status").textContent = message;
  console.log(message);
});

document.querySelector("#send").addEventListener("click", () => {
  events.printInBackend();
  document.querySelector("#status").textContent = "Message sent to Nim.";
});

app.ready();
