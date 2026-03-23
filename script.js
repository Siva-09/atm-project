// Fake database (same like your C++ users)
let users = {
  "1234": {name:"Ravi", balance:5000, history:[]},
  "1111": {name:"Amit", balance:3000, history:[]},
  "2222": {name:"Neha", balance:7000, history:[]},
  "3333": {name:"Rahul", balance:9000, history:[]},
  "4444": {name:"Priya", balance:8000, history:[]}
};

let currentUser = null;

// LOGIN
function login(){
    let pin = document.getElementById("pin").value;

    if(users[pin]){
        currentUser = users[pin];

        document.getElementById("loginBox").classList.add("hidden");
        document.getElementById("menuBox").classList.remove("hidden");

        document.getElementById("welcome").innerHTML = "Welcome, " + currentUser.name;
        document.getElementById("msg").innerHTML = "";
    }
    else{
        document.getElementById("msg").innerHTML = "❌ Incorrect PIN";
    }
}


// DEPOSIT
function deposit(){
    let amt = prompt("Enter deposit amount:");

    if(amt > 0){
        amt = parseFloat(amt);
        currentUser.balance += amt;
        currentUser.history.push("Deposited ₹" + amt);
    }else{
        alert("Invalid Amount");
    }
}

// WITHDRAW
function withdraw(){
    let amt = prompt("Enter withdraw amount:");

    if(amt > currentUser.balance){
        document.getElementById("output").innerHTML = "❌ Insufficient Balance";
    }
    else if(amt > 0){
        amt = parseFloat(amt);
        currentUser.balance -= amt;
        currentUser.history.push("Withdrawn ₹" + amt);
    }
    else{
        alert("Invalid Amount");
    }
}

// CHECK BALANCE
function showBalance(){
    document.getElementById("output").innerHTML =
        "💰 Current Balance: ₹" + currentUser.balance;
}

// TRANSACTION HISTORY
function showHistory(){
    let box = document.getElementById("historyBox");
    box.innerHTML = "<b>📜 Transaction History:</b><br>";

    if(currentUser.history.length == 0){
        box.innerHTML += "No transactions yet.";
    }
    else{
        currentUser.history.forEach(h => {
            box.innerHTML += h + "<br>";
        });
    }
}

// LOGOUT
function logout(){
    location.reload();
}