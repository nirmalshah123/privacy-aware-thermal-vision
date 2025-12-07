window.onload = () => load();
function load() {
    tableCreate();
    load_gradient();
    setInterval(print_picture, 250);
}

function tableCreate() {
    //body reference 
    var body = document.getElementById("camera");

    // create elements <table> and a <tbody>
    var tbl = document.createElement("table");
    var tblBody = document.createElement("tbody");

    // cells creation
    for (var j = 0; j < 24; j++) {
        // table row creation
        var row = document.createElement("tr");

        for (var i = 0; i < 32; i++) {
            // create element <td> and text node 
            //Make text node the contents of <td> element
            // put <td> at end of the table row
            var cell = document.createElement("td");
            //var cellText = document.createTextNode("" + j + " " + i);
            // add id to each cell
            cell.id = j * 32 + i;

            //cell.appendChild(cellText);
            row.appendChild(cell);
        }

        //row added to end of table body
        tblBody.appendChild(row);
    }
    // set class "camera" to <table> element
    tbl.className = "camera";

    // append the <tbody> inside the <table>
    tbl.appendChild(tblBody);

    // put <table> in the <body>
    body.appendChild(tbl);
    // tbl border attribute to 
    tbl.setAttribute("border", "0");
}

function load_gradient() {
    console.log("gradient called");
    var xhr = new XMLHttpRequest();
    xhr.open('GET', 'gradient', true);
    xhr.responseType = 'arraybuffer';
    var cell = document.getElementById("temperature_scale");
    console.log("cell: " + cell);
    xhr.onload = function (e) {
        if (this.status == 200) {
            var uInt32Array = new Uint32Array(this.response);
            console.log("length: " + uInt32Array.length);
            var background_image = "linear-gradient(90deg"
            for (var i = 0; i < uInt32Array.length; i++) {
                background_image += ', #' + uInt32Array[i].toString(16).padStart(6, '0');
            }
            background_image += ')';
            cell.style.backgroundImage = background_image;
            console.log("background image: " + background_image);
            console.log("real background image: " + cell.style.backgroundImage);
            console.log("scale printed with length: " + uInt32Array.length);
        }
    };
    xhr.send(null);
}



function print_picture() {
    console.log("capturing ...");
    /* make a get request to pic */
    var xhr = new XMLHttpRequest();
    xhr.open('GET', 'pic', true);
    xhr.responseType = 'arraybuffer';
    xhr.timeout = 3000;
    xhr.onload = function () {
        if (this.status == 200) {
            var float32Array = new Float32Array(this.response);
            var uInt8Array = new Uint8Array(this.response);

            //console.log("length: " + uInt8Array.length);
            if (uInt8Array.length > 3) {
                var min = float32Array[0];
                var max = float32Array[1];
                document.getElementById("v1").innerHTML = min.toFixed(2);
                document.getElementById("v5").innerHTML = max.toFixed(2);
                document.getElementById("v3").innerHTML = ((min + max) / 2).toFixed(1);
                document.getElementById("v2").innerHTML = (0.75 * min + 0.25 * max).toFixed(1);
                document.getElementById("v4").innerHTML = (0.25 * min + 0.75 * max).toFixed(1);

                /* for each cell in the table, set the background color to the color of the cell */
                for (var i = 0; i < (uInt8Array.length-8)/3; i++) {
                    try {
                    var cell = document.getElementById(i);
                    //cell.style.backgroundColor = 'rgb(' + uInt8Array[3*i+8] + ',' + uInt8Array[3*i + 9] + ',' + uInt8Array[3*i + 10] + ')';
                    cell.style.backgroundColor = '#' + uInt8Array[3*i+8].toString(16).padStart(2, '0') + uInt8Array[3*i + 9].toString(16).padStart(2, '0') + uInt8Array[3*i + 10].toString(16).padStart(2, '0');
                    } catch (e) {
                        console.log("error: " + e);
                        console.log("i: " + i);
                        console.log(uInt8Array[3*i+8].toString(16).padStart(2, '0'))
                        console.log(uInt8Array[3*i + 9].toString(16).padStart(2, '0'))
                        console.log(uInt8Array[3*i + 10].toString(16).padStart(2, '0'))
                        }
                }
            }
            console.log("picture printed with length: " + uInt8Array.length);
        }
    };
    xhr.send(null);
}

