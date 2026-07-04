
let gameSeq = [];
let userSeq = []; 
let btns = ["red", "yellow", "green","purple"];

let started = false;
let level = 0;
let score = 0;

let h2 = document.querySelector('h2');
let h3 = document.querySelector('h3');

document.addEventListener("keypress", function(){
    if( started == false)
    {
        console.log("Game start ");
        started = true;
        levelup();
    }
});

function gameFlash(btn){
    btn.classList.add("flash");
    setTimeout(function(){
        btn.classList.remove("flash");
    },350);
}

function userFlash(btn){
    btn.classList.add("flash-user");
    setTimeout(function(){
        btn.classList.remove("flash-user");
    },200);
}


function levelup()
{
    userSeq =[]; 
    level++;
    h2.innerText = `Level : ${level}`;


    let randIdx = Math.floor(Math.random() * 4);
    let randColour = btns[randIdx];
    let randBtn = document.querySelector(`.${randColour}`);
    // console.log(randBtn);
    // console.log(randColour);
    // console.log(randIdx);
    gameSeq.push(randColour);
    console.log(gameSeq);
    gameFlash(randBtn);
}


function checkAns(idx)
{
    //console.log(`current level :`, level);
    //let idx = level-1;
    if(userSeq[idx] === gameSeq[idx])
    {
        if(userSeq.length == gameSeq.length)
        {
            setTimeout(levelup, 1000);
        }
        console.log("same value");
    }else{
        h2.innerHTML = `Game over! <u> Your score was ${level} </u> <br> Press any key to start again`;

        if(score < level)
        {
            const mscore = level;
            printHighscore(mscore);
        }
        document.querySelector("body").style.backgroundColor = "red";
        
        addEventListener("keypress", function(){ 
            document.querySelector("body").style.backgroundColor = "white";
        });

        reset();
    }
}

function btnFlash(){
    let btn = this;
    userFlash(btn);
    //console.log(this);

    let userColor = btn.getAttribute("id");
    //console.log(userColor);
    userSeq.push(userColor);
    //console.log(userSeq);
    checkAns(userSeq.length - 1);
}

let allBtns = document.querySelectorAll(".btn");
for(btn of allBtns)
{
    btn.addEventListener("click", btnFlash);
}


function reset()
{
    started = false;
    level = 0;
    gameSeq = [];
    userSeq = [];
}
function printHighscore(mlevel)
{
    h3.innerText = `High Score ${mlevel}`;
}


