const canvas = document.getElementById("canvas");
const ctx = canvas.getContext("2d");

const fileInput = document.getElementById("fileInput");
const modo = document.getElementById("modo");
const rotacion = document.getElementById("rotacion");
const posX = document.getElementById("posX");
const posY = document.getElementById("posY");
const reset = document.getElementById("reset");

const ANCHO = 128;
const ALTO = 160;

const imagen = new Image();
let imagenCargada = false;
let currentRotation = 0;

// Indica si la imagen está girada 90° o 270°
function esRotada() {
    return currentRotation === 90 || currentRotation === 270;
}

// Mostrar las barras de posición solo en modo recorte
function actualizarControles() {
    const mostrar = modo.value === "crop";

    posX.style.display = mostrar ? "block" : "none";
    posY.style.display = mostrar ? "block" : "none";

    posX.previousElementSibling.style.display = mostrar ? "block" : "none";
    posY.previousElementSibling.style.display = mostrar ? "block" : "none";
}

// Tamaño visual (ya rotado y escalado) que ocupa la imagen en el canvas
function obtenerDimensiones() {
    if (modo.value === "stretch") {
        return { ancho: ANCHO, alto: ALTO };
    }

    const anchoOriginal = esRotada() ? imagen.height : imagen.width;
    const altoOriginal = esRotada() ? imagen.width : imagen.height;

    // crop: cubrir el canvas (puede recortar). Otros modos: ajustar sin distorsionar
    const combinar = modo.value === "crop" ? Math.max : Math.min;
    const escala = combinar(ANCHO / anchoOriginal, ALTO / altoOriginal);

    return {
        ancho: anchoOriginal * escala,
        alto: altoOriginal * escala
    };
}

// Dibujar imagen en el canvas
function dibujarImagen() {
    
    ctx.clearRect(0, 0, ANCHO, ALTO);

    if (!imagenCargada) {
        ctx.fillStyle = "#eeeeee";
        ctx.fillRect(0, 0, ANCHO, ALTO);
        return;
    }

    const angulo = currentRotation * Math.PI / 180;
    const dimensiones = obtenerDimensiones();

    let desplazamientoX = Number(posX.value) * ANCHO / 100;
    let desplazamientoY = Number(posY.value) * ALTO / 100;

    // Limitar movimiento para evitar espacios vacíos (solo en crop)
    if (modo.value === "crop") {
        const maxX = Math.max(0, (dimensiones.ancho - ANCHO) / 2);
        const maxY = Math.max(0, (dimensiones.alto - ALTO) / 2);

        desplazamientoX = desplazamientoX * maxX / 200
        desplazamientoY = desplazamientoY * maxY / 200
    }

    // Tamaño en el sistema de coordenadas de la imagen (antes de rotar)
    const anchoImagen = esRotada() ? dimensiones.alto : dimensiones.ancho;
    const altoImagen = esRotada() ? dimensiones.ancho : dimensiones.alto;

    ctx.save();

    ctx.beginPath();
    ctx.rect(0, 0, ANCHO, ALTO);
    ctx.clip();

    ctx.translate(ANCHO / 2 + desplazamientoX, ALTO / 2 + desplazamientoY);
    ctx.rotate(angulo);

    ctx.drawImage(
        imagen,
        -anchoImagen / 2,
        -altoImagen / 2,
        anchoImagen,
        altoImagen
    );

    ctx.restore();
}

// Al cambiar de modo: reiniciar posición en estirar, actualizar controles y redibujar
function cambiarModo() {
    if (modo.value === "stretch") {
        posX.value = "0";
        posY.value = "0";
    }

    actualizarControles();
    dibujarImagen();
}

// Handlers de la imagen (se asignan una sola vez)
imagen.onload = function () {
    imagenCargada = true;
    posX.value = "0";
    posY.value = "0";
    actualizarControles();
    dibujarImagen();
};

imagen.onerror = function () {
    alert("No se pudo cargar la imagen.");
};

// Cargar imagen sin rotarla automáticamente
fileInput.addEventListener("change", function () {
    const archivo = this.files[0];

    if (!archivo) return;

    if (!archivo.type.startsWith("image/")) {
        alert("Seleccioná un archivo de imagen válido.");
        return;
    }

    imagen.src = URL.createObjectURL(archivo);
});

rotacion.addEventListener("click", function () {
    currentRotation = (currentRotation + 90) % 360;
    cambiarModo()
});

modo.addEventListener("change", cambiarModo);

[posX, posY].forEach(function (control) {
    control.addEventListener("input", dibujarImagen);
});

// Restablecer los ajustes
reset.addEventListener("click", function () {
    modo.value = "crop";
    currentRotation = 0;
    posX.value = "0";
    posY.value = "0";

    cambiarModo();
});


function canvasToRGB565(canvas, littleEndian = true) {
  const ctx = canvas.getContext('2d');
  const { width, height } = canvas;
  const { data } = ctx.getImageData(0, 0, width, height);

  const buffer = new ArrayBuffer(width * height * 2);
  const view = new DataView(buffer);

  for (let p = 0, o = 0; p < data.length; p += 4, o += 2) {
    const r = data[p] >> 3;
    const g = data[p + 1] >> 2;
    const b = data[p + 2] >> 3;
    view.setUint16(o, (r << 11) | (g << 5) | b, littleEndian);
  }
  return buffer;
}

function uploadCanvas(canvas, filename = 'img.bin') {
  const form = document.getElementById('subirImagen');
  const input = document.getElementById('imgInput');

  const file = new File([canvasToRGB565(canvas)], filename, { type: 'application/octet-stream' });
  const transfer = new DataTransfer();
  transfer.items.add(file);
  input.files = transfer.files;

  fetch(form.action, { method: 'POST', body: new FormData(form) })
    .then(async (res) => {
      const text = await res.text();
      if (res.ok) {
        alert('Archivo subido correctamente');
      } else {
        alert('Error: ' + text);
      }
    })
    .catch(() => {
      alert('Error de conexión');
    });
}

// Inicialización
actualizarControles();
dibujarImagen();