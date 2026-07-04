
let speech = new SpeechSynthesisUtterance();

let voices = [];

let btn = document.querySelector("button");

btn.addEventListener("click", ()=>{
    speech.text = document.querySelector("textarea").value;
    window.speechSynthesis.speak(speech);
});


let voiceSelect = document.querySelector("select");

window.speechSynthesis.onvoiceschanged = () =>{
    // these provide all the voices in your devices
    voices = window.speechSynthesis.getVoices();
    // by default voice is 0 idx
    speech.voice = voices[0];


    // display All voices in drop down
    voices.forEach((voice, i) => (voiceSelect.options[i] = new Option(voice.name, i)));

}


// It will change the voice in the form of user need
voiceSelect.addEventListener("change", () => {
    speech.voice = voices[voiceSelect.value];
})