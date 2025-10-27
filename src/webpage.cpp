const char *webpage = R"html(
  
<!DOCTYPE html>
<html lang="es">
  <head>
    <title>Control Remoto RC-CAR</title>
    <meta charset="utf-8" />
    <meta
      name="viewport"
      content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no"
    />
    <link
      href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.0/dist/css/bootstrap.min.css"
      rel="stylesheet"
      integrity="sha384-9ndCyUaIbzAi2FUVXJi0CjmCapSmO7SnpJef0486qhLnuZ2cdeRhO02iuK6FUUVM"
      crossorigin="anonymous"
    />
    <script src="https://ajax.googleapis.com/ajax/libs/jquery/1.12.4/jquery.min.js"></script>
    <style>
      #range-slider {
        width: 90%; /* Set the width to occupy the entire available space */
        height: 20px; /* Increase the height to make the slider taller */
        /* Add any additional styling properties as needed */
      }
      .btn-animate {
        transition: transform 0.2s ease;
      }
      .btn-animate:active {
        transform: scale(0.9);
      }
      * {
        touch-action: manipulation;
      }
    </style>
  </head>

  <body
    style="
      height: 100vh;
      background-color: white;
      display: flex;
      align-items: center;
      justify-content: center;
    "
  >
    <div
      class="cont"
      style="
        display: grid;
        grid-template-columns: repeat(3);
        grid-template-rows: repeat(5);
      "
    >
      <!--LightsOff-->
      <div
        class=""
        style="
          grid-row: 1;
          grid-column: 1;
          text-align: center;
          margin-bottom: 10px;
        "
      >
        <button
          title="lightOff"
          class="btn btn-warning btn-lg btn-animate"
          style="font-size: 1.5rem; padding: 20px 25px"
          ontouchstart='makeAjaxCall("LightsOff")'
        >
          <svg
            xmlns="http://www.w3.org/2000/svg"
            width="32"
            height="32"
            fill="currentColor"
            class="bi bi-lightbulb-fill"
            viewBox="0 0 16 16"
          >
            <path
              d="M2 6a6 6 0 1 1 10.174 4.31c-.203.196-.359.4-.453.619l-.762 1.769A.5.5 0 0 1 10.5 13h-5a.5.5 0 0 1-.46-.302l-.761-1.77a1.964 1.964 0 0 0-.453-.618A5.984 5.984 0 0 1 2 6zm3 8.5a.5.5 0 0 1 .5-.5h5a.5.5 0 0 1 0 1l-.224.447a1 1 0 0 1-.894.553H6.618a1 1 0 0 1-.894-.553L5.5 15a.5.5 0 0 1-.5-.5z"
            />
          </svg>
        </button>
      </div>

      <!--LightsOn-->
      <div class="" style="grid-row: 1; grid-column: 2; text-align: center">
        <button
          title="lightOn"
          class="btn btn-warning btn-lg btn-animate"
          style="font-size: 1.5rem; padding: 20px 25px"
          ontouchstart='makeAjaxCall("LightsOn")'
        >
          <svg
            xmlns="http://www.w3.org/2000/svg"
            width="32"
            height="32"
            fill="currentColor"
            class="bi bi-lightbulb"
            viewBox="0 0 16 16"
          >
            <path
              d="M2 6a6 6 0 1 1 10.174 4.31c-.203.196-.359.4-.453.619l-.762 1.769A.5.5 0 0 1 10.5 13a.5.5 0 0 1 0 1 .5.5 0 0 1 0 1l-.224.447a1 1 0 0 1-.894.553H6.618a1 1 0 0 1-.894-.553L5.5 15a.5.5 0 0 1 0-1 .5.5 0 0 1 0-1 .5.5 0 0 1-.46-.302l-.761-1.77a1.964 1.964 0 0 0-.453-.618A5.984 5.984 0 0 1 2 6zm6-5a5 5 0 0 0-3.479 8.592c.263.254.514.564.676.941L5.83 12h4.342l.632-1.467c.162-.377.413-.687.676-.941A5 5 0 0 0 8 1z"
            />
          </svg>
        </button>
      </div>

      <!--LightsAuto-->
      <div style="grid-row: 1; grid-column: 3; text-align: center">
        <button
          class="btn btn-warning btn-lg btn-animate"
          style="font-size: 1rem; padding: 26px 20px"
          ontouchstart='makeAjaxCall("LightsAuto")'
        >
          <label class="fw-bold">AUTO</label>
        </button>
      </div>

      <!--Slider-->
      <div style="grid-row: 2; grid-column: 1 / span 3; text-align: center">
        <h2>Velocidad</h2>
        <input
          type="range"
          min="60"
          max="255"
          value="255"
          id="range-slider"
          onchange='makeAjaxCall("changeSpeed?speed=" + this.value)'
        />
      </div>

      <!--Servo Angle Controls-->
      <div style="grid-row: 3; grid-column: 1 / span 3; text-align: center">
        <h3>Angulos del Servo</h3>
        <div style="display: flex; justify-content: space-around; margin-top: 10px">
          <div>
            <label>Izquierda:</label>
            <input
              type="range"
              min="0"
              max="180"
              value="45"
              onchange='makeAjaxCall("changeServoLeft?angle=" + this.value)'
            />
          </div>
          <div>
            <label>Centro:</label>
            <input
              type="range"
              min="0"
              max="180"
              value="90"
              onchange='makeAjaxCall("changeServoCenter?angle=" + this.value)'
            />
          </div>
          <div>
            <label>Derecha:</label>
            <input
              type="range"
              min="0"
              max="180"
              value="135"
              onchange='makeAjaxCall("changeServoRight?angle=" + this.value)'
            />
          </div>
        </div>
      </div>

      <!--Forward-->
      <div
        class="align-items-start justify-content-center"
        style="grid-column: 2; grid-row: 4; text-align: center"
      >
        <div class="">
          <button
            id="drive"
            type="button"
            class="btn btn-dark btn-lg btn-animate"
            style="border-radius: 80px; font-size: 1.5rem; padding: 30px 30px"
            ontouchstart='makeAjaxCall("forward")'
            ontouchend='makeAjaxCall("driveStop")'
          >
            <svg
              xmlns="http://www.w3.org/2000/svg"
              width="50"
              height="50"
              fill="currentColor"
              class="bi bi-caret-up-fill"
              viewBox="0 0 16 16"
            >
              <path
                d="m7.247 4.86-4.796 5.481c-.566.647-.106 1.659.753 1.659h9.592a1 1 0 0 0 .753-1.659l-4.796-5.48a1 1 0 0 0-1.506 0z"
              />
            </svg>
          </button>
        </div>
      </div>

      <!--Reverse-->
      <div
        class="align-items-end justify-content-center"
        style="grid-column: 2; grid-row: 6; text-align: center"
      >
        <div class="">
          <button
            id="back"
            type="button"
            class="btn btn-dark btn-lg btn-animate"
            style="border-radius: 80px; font-size: 1.5rem; padding: 30px 30px"
            ontouchstart='makeAjaxCall("back")'
            ontouchend='makeAjaxCall("driveStop")'
          >
            <svg
              xmlns="http://www.w3.org/2000/svg"
              width="50"
              height="50"
              fill="currentColor"
              class="bi bi-caret-down-fill"
              viewBox="0 0 16 16"
            >
              <path
                d="M7.247 11.14 2.451 5.658C1.885 5.013 2.345 4 3.204 4h9.592a1 1 0 0 1 .753 1.659l-4.796 5.48a1 1 0 0 1-1.506 0z"
              />
            </svg>
          </button>
        </div>
      </div>

      <!--TurnLeft-->
      <div class="" style="grid-row: 5; grid-column: 1; text-align: end">
        <button
          id="left"
          type="button"
          class="btn btn-dark btn-lg btn-animate"
          style="border-radius: 80px; font-size: 1.5rem; padding: 30px 30px"
          ontouchstart='makeAjaxCall("left")'
          ontouchend='makeAjaxCall("steerStop")'
        >
          <svg
            xmlns="http://www.w3.org/2000/svg"
            width="50"
            height="50"
            fill="currentColor"
            class="bi bi-caret-left-fill"
            viewBox="0 0 16 16"
          >
            <path
              d="m3.86 8.753 5.482 4.796c.646.566 1.658.106 1.658-.753V3.204a1 1 0 0 0-1.659-.753l-5.48 4.796a1 1 0 0 0 0 1.506z"
            />
          </svg>
        </button>
      </div>

      <!--TurnRight-->
      <div class="" style="grid-row: 5; grid-column: 3; text-align: start">
        <button
          id="right"
          type="button"
          class="btn btn-dark btn-lg btn-animate"
          style="border-radius: 80px; font-size: 1.5rem; padding: 30px 30px"
          ontouchstart='makeAjaxCall("right")'
          ontouchend='makeAjaxCall("steerStop")'
        >
          <svg
            xmlns="http://www.w3.org/2000/svg"
            width="50"
            height="50"
            fill="currentColor"
            class="bi bi-caret-right-fill"
            viewBox="0 0 16 16"
          >
            <path
              d="m12.14 8.753-5.482 4.796c-.646.566-1.658.106-1.658-.753V3.204a1 1 0 0 1 1.659-.753l5.48 4.796a1 1 0 0 1 0 1.506z"
            />
          </svg>
        </button>
      </div>
    </div>

    <script>
      function makeAjaxCall(url) {
        $.ajax({ url: url });
      }
    </script>
    <script>
      document.addEventListener("keydown", function (event) {
        if (event.keyCode == 37) {
          //Left Arrow
          makeAjaxCall("left");
        } else if (event.keyCode == 39) {
          //Right Arrow
          makeAjaxCall("right");
        } else if (event.keyCode == 38) {
          //Up Arrow
          makeAjaxCall("forward");
        } else if (event.keyCode == 40) {
          //Down Arrow
          makeAjaxCall("back");
        }
      });

      document.addEventListener("keyup", function (event) {
        if (event.keyCode == 37 || event.keyCode == 39) {
          //Left or Right Arrow
          makeAjaxCall("steerStop");
        } else if (event.keyCode == 38 || event.keyCode == 40) {
          //Up or Down Arrow
          makeAjaxCall("driveStop");
        }
      });
    </script>
    <!-- Code injected by live-server -->
    <script>
      // <![CDATA[  <-- For SVG support
      if ("WebSocket" in window) {
        (function () {
          function refreshCSS() {
            var sheets = [].slice.call(document.getElementsByTagName("link"));
            var head = document.getElementsByTagName("head")[0];
            for (var i = 0; i < sheets.length; ++i) {
              var elem = sheets[i];
              var parent = elem.parentElement || head;
              parent.removeChild(elem);
              var rel = elem.rel;
              if (
                (elem.href && typeof rel != "string") ||
                rel.length == 0 ||
                rel.toLowerCase() == "stylesheet"
              ) {
                var url = elem.href.replace(/(&|\?)_cacheOverride=\d+/, "");
                elem.href =
                  url +
                  (url.indexOf("?") >= 0 ? "&" : "?") +
                  "_cacheOverride=" +
                  new Date().valueOf();
              }
              parent.appendChild(elem);
            }
          }
          var protocol =
            window.location.protocol === "http:" ? "ws://" : "wss://";
          var address =
            protocol + window.location.host + window.location.pathname + "/ws";
          var socket = new WebSocket(address);
          socket.onmessage = function (msg) {
            if (msg.data == "reload") window.location.reload();
            else if (msg.data == "refreshcss") refreshCSS();
          };
          if (
            sessionStorage &&
            !sessionStorage.getItem("IsThisFirstTime_Log_From_LiveServer")
          ) {
            console.log("Live reload enabled.");
            sessionStorage.setItem("IsThisFirstTime_Log_From_LiveServer", true);
          }
        })();
      } else {
        console.error(
          "Upgrade your browser. This Browser is NOT supported WebSocket for Live-Reloading."
        );
      }
      // ]]>
    </script>
  </body>
</html>

)html";
