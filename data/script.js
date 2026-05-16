function send() {
  let r = Math.round((document.getElementById("r").value/10)*255);
  let g = Math.round((document.getElementById("g").value/10)*255);
  let b = Math.round((document.getElementById("b").value/10)*255);

  fetch(`/set?r=${r}&g=${g}&b=${b}`);
}

document.getElementById("r").oninput = send;
document.getElementById("g").oninput = send;
document.getElementById("b").oninput = send;