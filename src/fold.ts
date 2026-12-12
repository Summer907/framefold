import {
  BufferGeometry,
  CanvasTexture,
  DoubleSide,
  Float32BufferAttribute,
  Mesh,
  OrthographicCamera,
  Scene,
  ShaderMaterial,
  WebGLRenderer,
} from 'three'

export type Paper = { element: HTMLElement; draw: (progress: number) => void }

// A single indexed mesh. Each ribbon keeps its own UVs after the seams open.
// The projection is done in the vertex shader so frame zero is pixel aligned.
export function fold(texture: HTMLCanvasElement): Paper {
  const renderer = new WebGLRenderer({
    alpha: true,
    antialias: true,
    powerPreference: 'high-performance',
  })
  renderer.setSize(1920, 1080, false)
  const scene = new Scene()
  const camera = new OrthographicCamera(-1, 1, 1, -1, 0, 10)
  const geometry = new BufferGeometry()
  const positions: number[] = [],
    indices: number[] = []
  const rows = 46,
    segments = 112
  for (let row = 0; row < rows; row++) {
    const first = positions.length / 3
    for (let x = 0; x <= segments; x++) {
      for (let side = 0; side <= 1; side++)
        positions.push(x / segments, (row + side) / rows, (row + 0.5) / rows)
      if (x < segments) {
        const a = first + x * 2
        indices.push(a, a + 2, a + 1, a + 1, a + 2, a + 3)
      }
    }
  }
  geometry.setAttribute('position', new Float32BufferAttribute(positions, 3))
  geometry.setIndex(indices)
  const map = new CanvasTexture(texture)
  map.anisotropy = Math.min(4, renderer.capabilities.getMaxAnisotropy())
  const material = new ShaderMaterial({
    side: DoubleSide,
    uniforms: { paper: { value: map }, t: { value: 0 } },
    vertexShader: `
    uniform float t;
    varying vec2 original;
    varying float shade, edge, age;
    mat2 rot(float a){ return mat2(cos(a),sin(a),-sin(a),cos(a)); }
    void main(){
      original=position.xy;
      float lane=position.z;
      float id=floor(lane*46.);
      float seed=fract(sin(id*72.813)*4318.443);
      vec2 d=vec2((position.x-.713)*1.77778,lane-.518);
      float r=length(d);
      float nearWave=smoothstep(0.,.22,t-.155*r);
      float time=smoothstep(.035,1.,t-.115*r+.055*seed);
      float pull=smoothstep(.02,.78,t-.16*r);
      float bend=sin(5.*d.x+lane*7.-t*5.);
      float side=lane>.518?1.:-1.;
      float v=position.y-lane;
      float twist=nearWave*(.83+.78*bend)+time*(2.6+5.*seed+4.*d.x);
      float curve=(t*3.8-r*4.+lane*2.);
      vec3 p=vec3(d,0.);
      p.z+=nearWave*(.235*cos(r*5.-t*9.)+.075*bend);
      p.y+=side*pull*(.06+.24*seed+.14*cos(curve));
      p.y+=pull*(.19*sin(3.*d.x+lane*5.+t*5.));
      p.x+=pull*(.14*bend-.15+seed*.3);
      p.z+=time*(1.56+seed*.8+.59*sin(d.x*3.+lane*4.+t*4.));
      p.y+=v*cos(twist);
      p.z+=v*sin(twist);
      p.xy=rot(time*(1.1+.95*seed)+pull*.16)*p.xy;
      p.xy*=1.+time*2.4;
      p.xy+=vec2(.213*1.77778,.018)*(1.-smoothstep(0.,.49,t));
      float w=1.-p.z*.61;
      gl_Position=vec4(p.x*1.125,p.y*2.,-.195*p.z,w);
      shade=.55+.45*cos(twist+.5*pull)+.48*bend*nearWave;
      age=time;
      edge=v*92.;
    }`,
    fragmentShader: `
    varying vec2 original;
    varying float shade, edge, age;
    uniform sampler2D paper;
    void main(){
      vec3 ink=texture2D(paper,original).rgb;
      vec3 shadow=mix(vec3(.68,.18,.095),vec3(.05,.10,.14),smoothstep(.04,.57,age));
      vec3 surface=gl_FrontFacing?ink:mix(vec3(1.,.29,.12),ink.bgr,.29);
      vec3 color=mix(shadow,surface,clamp(shade,0.,1.));
      float rim=smoothstep(.76,.99,abs(edge))*smoothstep(.0,.14,age);
      color+=rim*vec3(.71,.41,.21);
      gl_FragColor=vec4(color,1.);
    }`,
  })
  const sheets = new Mesh(geometry, material)
  sheets.frustumCulled = false
  scene.add(sheets)
  function draw(progress: number) {
    material.uniforms.t.value = progress
    renderer.render(scene, camera)
  }
  draw(0)
  return { element: renderer.domElement, draw }
}
